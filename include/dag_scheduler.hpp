#ifndef DAG_SCHEDULER_HPP
#define DAG_SCHEDULER_HPP

#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace systems {

class DAGTaskScheduler {
public:
    void add_task(const std::string& id, int priority = 0) {
        if (tasks_.find(id) == tasks_.end()) {
            tasks_[id] = priority;
            indegree_[id] = 0;
            adj_[id] = std::vector<std::string>();
        } else {
            tasks_[id] = priority;
        }
    }

    // Add dependency: `prereq` must complete before `task`
    void add_dependency(const std::string& prereq, const std::string& task) {
        if (tasks_.find(prereq) == tasks_.end()) {
            add_task(prereq, 0);
        }
        if (tasks_.find(task) == tasks_.end()) {
            add_task(task, 0);
        }
        adj_[prereq].push_back(task);
        ++indegree_[task];
    }

    // Kahn's topological sort with priority max-heap tie-breaking: O((V + E) log V)
    std::vector<std::string> build_execution_order() const {
        struct ReadyItem {
            int priority;
            std::string id;
            bool operator<(const ReadyItem& other) const {
                if (priority != other.priority) {
                    return priority < other.priority;
                }
                return id > other.id;  // lexicographical tie-break
            }
        };

        std::unordered_map<std::string, int> deg = indegree_;
        std::priority_queue<ReadyItem> pq;
        for (auto it = deg.begin(); it != deg.end(); ++it) {
            if (it->second == 0) {
                pq.push(ReadyItem{tasks_.at(it->first), it->first});
            }
        }

        std::vector<std::string> order;
        order.reserve(tasks_.size());

        while (!pq.empty()) {
            ReadyItem cur = pq.top();
            pq.pop();
            order.push_back(cur.id);

            const std::vector<std::string>& neighbors = adj_.at(cur.id);
            for (std::size_t i = 0; i < neighbors.size(); ++i) {
                const std::string& next_id = neighbors[i];
                --deg[next_id];
                if (deg[next_id] == 0) {
                    pq.push(ReadyItem{tasks_.at(next_id), next_id});
                }
            }
        }

        if (order.size() != tasks_.size()) {
            throw std::runtime_error("Cyclic dependency detected in task graph");
        }
        return order;
    }

private:
    std::unordered_map<std::string, int> tasks_;
    std::unordered_map<std::string, int> indegree_;
    std::unordered_map<std::string, std::vector<std::string> > adj_;
};

}  // namespace systems

#endif
