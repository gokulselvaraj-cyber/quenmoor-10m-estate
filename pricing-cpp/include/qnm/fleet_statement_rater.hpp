// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet statement inputs as supplied by the quoting front ends.
struct FleetStatementInput {
    std::string statement_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string created_ts{};
    int container_count{};
    double rate_pct{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string created_by{};
};

/// FleetStatementRater reconciles fleet statement for the quarter-end accrual.
class FleetStatementRater {
public:
    explicit FleetStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetStatementInput& in) const;
    double rateDiscountByRoute(const FleetStatementInput& in) const;
    double rateExcessByRoute(const FleetStatementInput& in) const;
    double rateExcessForPeril(const FleetStatementInput& in) const;
    double rateDiscountForPeril(const FleetStatementInput& in) const;
    double rateLevyByClass(const FleetStatementInput& in) const;
    std::vector<std::string> validate(const FleetStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
