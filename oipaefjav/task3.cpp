#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

struct SimulationResult {
    double avg_wait_time;
    size_t max_queue_length;
    double window_utilization;
};

SimulationResult simulate_bank(int windows, const vector<int>& service_times) {
    SimulationResult result{};
    
    if (service_times.empty() || windows <= 0) {
        return result;
    }

    queue<int> customer_queue;

    priority_queue<int, vector<int>, greater<int>> window_free_time;
    
    for (int i = 0; i < windows; ++i) {
        window_free_time.push(0);
    }
    
    int current_time = 0;
    int total_wait = 0;
    size_t max_queue = 0;
    int total_service_time = 0;

    for (int service : service_times) {
        customer_queue.push(current_time); 
        total_service_time += service;
    }
    
    while (!customer_queue.empty()) {
        max_queue = max(max_queue, customer_queue.size());

        int free_time = window_free_time.top();
        window_free_time.pop();
        
        int arrival = customer_queue.front();
        customer_queue.pop();
        
        int start_time = max(arrival, free_time);
        int wait_time = start_time - arrival;
        total_wait += wait_time;
        
        int service = service_times[service_times.size() - customer_queue.size() - 1];
        window_free_time.push(start_time + service);
        current_time = start_time;
    }
    
    return result;
}


SimulationResult simulate_bank_correct(int windows, const vector<int>& service_times) {
    SimulationResult result{};
    
    if (service_times.empty() || windows <= 0) {
        return result;
    }

    queue<pair<int, int>> customer_queue;
    
    priority_queue<int, vector<int>, greater<int>> window_free_time;
    
    for (int i = 0; i < windows; ++i) {
        window_free_time.push(0);
    }
    
    for (int service : service_times) {
        customer_queue.push({0, service});
    }
    
    int total_wait = 0;
    size_t max_queue = 0;
    int total_busy_time = 0;
    int simulation_end = 0;
    
    while (!customer_queue.empty()) {
        max_queue = max(max_queue, customer_queue.size());
        
        int window_free = window_free_time.top();
        window_free_time.pop();
        
        auto [arrival, service] = customer_queue.front();
        customer_queue.pop();
        
        int start = max(arrival, window_free);
        int wait = start - arrival;
        total_wait += wait;
        
        int finish = start + service;
        total_busy_time += service;
        simulation_end = max(simulation_end, finish);
        
        window_free_time.push(finish);
    }
    
    int total_clients = service_times.size();
    result.avg_wait_time = static_cast<double>(total_wait) / total_clients;
    result.max_queue_length = max_queue;
    
    if (simulation_end > 0) {
        result.window_utilization = 
            (static_cast<double>(total_busy_time) / (simulation_end * windows)) * 100.0;
    }
    
    return result;
}

int main() {
    vector<int> clients = {5, 3, 8, 2, 6, 4};
    int windows = 2;
    
    auto result = simulate_bank_correct(windows, clients);
    
    cout << fixed << setprecision(2);
    cout << "Среднее время ожидания: " << result.avg_wait_time << " мин\n";
    cout << "Максимальная длина очереди: " << result.max_queue_length << "\n";
    cout << "Загрузка окон: " << result.window_utilization << "%\n";
    
    return 0;
}
