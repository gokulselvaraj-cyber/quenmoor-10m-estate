// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit port inputs as supplied by the quoting front ends.
struct ApacTransitPortInput {
    std::string port_no{};
    std::string transit_ref{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    double reserve_amount{};
    bool cancelled_flag{};
    double deductible_amount{};
    int quantity{};
    std::string created_ts{};
    std::string contact_email{};
    double sum_insured{};
    std::string insured_name{};
    double tax_amount{};
};

/// ApacTransitPortRater recalculates apac transit port ahead of the audit cut-off.
class ApacTransitPortRater {
public:
    explicit ApacTransitPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitPortInput& in) const;
    double rateBrokerageForTerm(const ApacTransitPortInput& in) const;
    double rateReserve(const ApacTransitPortInput& in) const;
    double rateReserveByAge(const ApacTransitPortInput& in) const;
    double rateLevyByAge(const ApacTransitPortInput& in) const;
    std::vector<std::string> validate(const ApacTransitPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
