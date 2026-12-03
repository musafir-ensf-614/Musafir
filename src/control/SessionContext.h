#ifndef SESSIONCONTEXT_H
#define SESSIONCONTEXT_H
#include "domain/User.h"
#include <memory>
class SessionContext {
public:
    static void begin(const std::shared_ptr<User>& user) { current_ = user; }
    static void end() { current_.reset(); }
    static bool isCustomer() { return current_ && current_->role() == "Customer"; }
    static bool isAgent() { return current_ && current_->role() == "Flight Agent"; }
    static bool isAdmin() { return current_ && current_->role() == "Administrator"; }
    static bool isGuest() { return !current_; }
    static bool ownsCustomer(int id) { return isCustomer() && current_->id() == id; }
    static bool canManageCustomer(int id) { return isAgent() || ownsCustomer(id); }
private:
    inline static std::shared_ptr<User> current_;
};
#endif
