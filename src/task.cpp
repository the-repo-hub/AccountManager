#include <utility>
#include "task.h"

Task::Task(
        task_type type, std::string username, std::string secondaryUsername, task_status status, task_section section
        ) : username(std::move(username)), secondaryUsername(std::move(secondaryUsername)) {
    switch (type) {
        case task_type::create:
            this->type="Create";
            break;
        case task_type::subscribe:
            this->type = "Running";
            break;
        case task_type::like:
            this->type = "Like";
            break;
        default:
            this->type="Unknown";
            break;
    }
    switch (status) {
        case task_status::queued:
            this->status="Queued";
            break;
        case task_status::done:
            this->status = "Done";
            break;
        case task_status::running:
            this->status = "Running";
            break;
        default:
            this->status="Unknown";
            break;
    }
    switch (section) {
        case task_section::telegram:
            this->section="Telegram";
            break;
        case task_section::instagram:
            this->section = "Instagram";
            break;
        default:
            this->section="Unknown";
            break;
    }
}
