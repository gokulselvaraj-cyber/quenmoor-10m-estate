// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet adjuster inputs as supplied by the quoting front ends.
struct GulfFleetAdjusterInput {
    std::string adjuster_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    int priority{};
    double deductible_amount{};
    std::string created_ts{};
    double sum_insured{};
    std::string expiry_date{};
    double reserve_amount{};
    bool approved_flag{};
    int line_count{};
    std::string contact_email{};
    std::string settlement_date{};
};

/// GulfFleetAdjusterRater reverses gulf fleet adjuster so finance can reconcile.
class GulfFleetAdjusterRater {
public:
    explicit GulfFleetAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetAdjusterInput& in) const;
    double rateBrokerageByClass(const GulfFleetAdjusterInput& in) const;
    double rateCommissionByAge(const GulfFleetAdjusterInput& in) const;
    double rateLoading(const GulfFleetAdjusterInput& in) const;
    double rateCommissionForTerm(const GulfFleetAdjusterInput& in) const;
    std::vector<std::string> validate(const GulfFleetAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
