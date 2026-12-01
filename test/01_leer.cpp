#include <fstream>
#include <iostream>
#include <string>
#include <optional>
#include <unordered_map>    
#include <queue>
using namespace std;

struct SchedSwitchEvent {
    int cpu;
    int64_t timestamp;

    string prevComm;
    int prevPid;
    int prevPrio;
    string prevState;

    string nextComm;
    int nextPid;
    int nextPrio;
};

struct ProcessInfo {
    string comm;
    int pid;
    int prio;
    int64_t lastTimestamp;
    int64_t cumulativeTime;
};

string extractField(const string& line, const string& fieldName){
    size_t value_start_pos = line.find(fieldName);
    size_t value_end_pos = line.find(' ', value_start_pos);
    return line.substr(value_start_pos + fieldName.length(), value_end_pos - value_start_pos - fieldName.length());
}

int extractCpu(const string& line) {
    size_t start = line.find('[');
    size_t end = line.find(']', start);

    return stoi(line.substr(start + 1, end - start - 1));
}

int64_t extractTimestamp(const string& line) {
    size_t end = line.find(": sched_switch:");
    size_t start = line.rfind(' ', end) + 1;

    string timestamp = line.substr(start, end - start);

    size_t dot = timestamp.find('.');

    int64_t seconds = stoll(timestamp.substr(0, dot));
    int64_t microseconds = stoll(timestamp.substr(dot + 1));

    return seconds * 1000000 + microseconds;
}


optional<SchedSwitchEvent> parseEvent(const string& line) {
    SchedSwitchEvent event;
    event.cpu = extractCpu(line);
    event.timestamp = extractTimestamp(line);
    event.prevComm = extractField(line, "prev_comm=");
    event.prevPid = stoi(extractField(line, "prev_pid="));
    event.prevPrio = stoi(extractField(line, "prev_prio="));
    event.prevState = extractField(line, "prev_state=");
    event.nextComm = extractField(line, "next_comm=");
    event.nextPid = stoi(extractField(line, "next_pid="));
    event.nextPrio = stoi(extractField(line, "next_prio="));

    return event;
}

void clasificarEvento(
    SchedSwitchEvent & event,
     unordered_map<int, ProcessInfo> & processMap,
     queue<ProcessInfo> & terminatedProcesses) {

    auto itPrev = processMap.find(event.prevPid);
    if (itPrev != processMap.end()) {
        ProcessInfo& p_temp = itPrev->second;
        p_temp.cumulativeTime += event.timestamp - p_temp.lastTimestamp;
        p_temp.lastTimestamp = -1;   

        if (event.prevState == "X" || event.prevState == "Z") {
            terminatedProcesses.push(p_temp);
            processMap.erase(itPrev); 
            
        }
    }
    if (event.nextPid == 0) return;
    
    auto itNext = processMap.find(event.nextPid);
    if (itNext != processMap.end()){
        ProcessInfo& p_temp = itNext->second;
        p_temp.lastTimestamp = event.timestamp;
    }
    else {
        ProcessInfo new_p;
        new_p.comm = event.nextComm;
        new_p.cumulativeTime = 0;
        new_p.lastTimestamp = event.timestamp;
        new_p.pid = event.nextPid;
        new_p.prio = event.nextPrio;
        processMap.emplace(event.nextPid,new_p);
    }
     

}



int main() { 
    ifstream archivo("/sys/kernel/tracing/trace_pipe");
    unordered_map<int, ProcessInfo> processMap;
    queue<ProcessInfo> terminatedProcesses;
    string linea;

    if (!archivo.is_open()) {
        cerr << "No se pudo abrir el archivo.\n";
        return 1;
    }

    while (getline(archivo, linea)) {
        cout << linea << '\n';
        SchedSwitchEvent event = parseEvent(linea).value();
        clasificarEvento(event, processMap, terminatedProcesses);
    }

    return 0;
}