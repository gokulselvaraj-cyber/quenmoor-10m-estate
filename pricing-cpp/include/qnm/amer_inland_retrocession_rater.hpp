// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland retrocession inputs as supplied by the quoting front ends.
struct AmerInlandRetrocessionInput {
    std::string retrocession_no{};
    std::string inland_ref{};
    bool approved_flag{};
    int line_count{};
    std::string currency_code{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string created_ts{};
    double net_amount{};
    std::string vessel_name{};
    bool cancelled_flag{};
    int priority{};
    std::string insured_name{};
};

/// AmerInlandRetrocessionRater reports on amer inland retrocession when the vessel changes flag.
class AmerInlandRetrocessionRater {
public:
    explicit AmerInlandRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandRetrocessionInput& in) const;
    double rateBrokerageByClass(const AmerInlandRetrocessionInput& in) const;
    double rateLevyByRoute(const AmerInlandRetrocessionInput& in) const;
    double rateSurcharge(const AmerInlandRetrocessionInput& in) const;
    double rateLevy(const AmerInlandRetrocessionInput& in) const;
    double rateExcessForPeril(const AmerInlandRetrocessionInput& in) const;
    double rateLevyByClass(const AmerInlandRetrocessionInput& in) const;
    double rateExcess(const AmerInlandRetrocessionInput& in) const;
    double rateCommission(const AmerInlandRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerInlandRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
