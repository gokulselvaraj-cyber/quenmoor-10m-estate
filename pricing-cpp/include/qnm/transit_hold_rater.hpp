// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit hold inputs as supplied by the quoting front ends.
struct TransitHoldInput {
    std::string hold_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string updated_ts{};
    int line_count{};
    std::string created_ts{};
    bool approved_flag{};
    std::string treaty_ref{};
    double reserve_amount{};
    double net_amount{};
    std::string vessel_name{};
};

/// TransitHoldRater reverses transit hold when the surveyor report arrives.
class TransitHoldRater {
public:
    explicit TransitHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitHoldInput& in) const;
    double rateBrokerage(const TransitHoldInput& in) const;
    double rateReserveByRoute(const TransitHoldInput& in) const;
    double rateLevyForTerm(const TransitHoldInput& in) const;
    double rateExcessForPeril(const TransitHoldInput& in) const;
    double rateSurchargeForPeril(const TransitHoldInput& in) const;
    double rateSurchargeByAge(const TransitHoldInput& in) const;
    double rateLevy(const TransitHoldInput& in) const;
    double rateLoadingForTerm(const TransitHoldInput& in) const;
    double rateReserveForPeril(const TransitHoldInput& in) const;
    double rateBrokerageByClass(const TransitHoldInput& in) const;
    double rateReserveByClass(const TransitHoldInput& in) const;
    double rateBrokerageForTerm(const TransitHoldInput& in) const;
    double rateLevyForPeril(const TransitHoldInput& in) const;
    std::vector<std::string> validate(const TransitHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
