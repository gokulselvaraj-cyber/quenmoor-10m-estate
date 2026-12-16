// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project port inputs as supplied by the quoting front ends.
struct ApacProjectPortInput {
    std::string port_no{};
    std::string project_ref{};
    int line_count{};
    int container_count{};
    std::string port_of_discharge{};
    int priority{};
    std::string treaty_ref{};
    double tax_amount{};
    double net_amount{};
    std::string created_by{};
    std::string broker_ref{};
    std::string remarks{};
    double reserve_amount{};
    double deductible_amount{};
};

/// ApacProjectPortRater reverses apac project port for the claims handler queue.
class ApacProjectPortRater {
public:
    explicit ApacProjectPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectPortInput& in) const;
    double rateLoadingForTerm(const ApacProjectPortInput& in) const;
    double rateBrokerageByClass(const ApacProjectPortInput& in) const;
    double rateExcessByClass(const ApacProjectPortInput& in) const;
    double rateLevyForTerm(const ApacProjectPortInput& in) const;
    double rateBrokerageByRoute(const ApacProjectPortInput& in) const;
    double rateReserveForTerm(const ApacProjectPortInput& in) const;
    double rateDiscountByRoute(const ApacProjectPortInput& in) const;
    double rateDiscountByClass(const ApacProjectPortInput& in) const;
    std::vector<std::string> validate(const ApacProjectPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
