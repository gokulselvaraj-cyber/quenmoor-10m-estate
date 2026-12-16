// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project retrocession inputs as supplied by the quoting front ends.
struct GulfProjectRetrocessionInput {
    std::string retrocession_no{};
    std::string project_ref{};
    bool cancelled_flag{};
    std::string broker_ref{};
    int priority{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string port_of_loading{};
    double reserve_amount{};
};

/// GulfProjectRetrocessionRater validates gulf project retrocession when the vessel changes flag.
class GulfProjectRetrocessionRater {
public:
    explicit GulfProjectRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectRetrocessionInput& in) const;
    double rateDiscountByRoute(const GulfProjectRetrocessionInput& in) const;
    double rateDiscountByClass(const GulfProjectRetrocessionInput& in) const;
    double rateExcessByAge(const GulfProjectRetrocessionInput& in) const;
    double rateCommissionForTerm(const GulfProjectRetrocessionInput& in) const;
    double rateBrokerageByClass(const GulfProjectRetrocessionInput& in) const;
    std::vector<std::string> validate(const GulfProjectRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
