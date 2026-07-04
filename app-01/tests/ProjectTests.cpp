#include "BugTask.hpp"
#include "FeatureTask.hpp"
#include "Project.hpp"

#include <cassert>
#include <memory>
#include <stdexcept>

int main() {
    Project project{"Projeto de teste"};
    project.addTask(std::make_unique<FeatureTask>(1, "Uma funcionalidade", Priority::low, 5));
    project.addTask(std::make_unique<BugTask>(2, "Um defeito", Priority::high, 3));

    assert(project.tasks().size() == 2);
    assert(project.completedCount() == 0);
    assert(project.remainingHours() == 11);

    const bool existingTaskCompleted = project.completeTask(2);
    const bool missingTaskCompleted = project.completeTask(999);
    assert(existingTaskCompleted);
    assert(!missingTaskCompleted);
    assert(project.completedCount() == 1);
    assert(project.remainingHours() == 5);

    bool duplicateRejected = false;
    try {
        project.addTask(std::make_unique<FeatureTask>(1, "ID repetido", Priority::medium, 1));
    } catch (const std::invalid_argument&) {
        duplicateRejected = true;
    }
    assert(duplicateRejected);

    return 0;
}
