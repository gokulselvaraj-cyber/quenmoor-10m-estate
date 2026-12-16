// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance excess inputs as supplied by the quoting front ends.
struct AmerReinsuranceExcessInput {
    std::string excess_no{};
    std::string reinsurance_ref{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    int priority{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string cargo_class{};
    double sum_insured{};
    double tax_amount{};
};

/// AmerReinsuranceExcessRater approves amer reinsurance excess after the broker amends the slip.
class AmerReinsuranceExcessRater {
public:
    explicit AmerReinsuranceExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceExcessInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceExcessInput& in) const;
    double rateSurcharge(const AmerReinsuranceExcessInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceExcessInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceExcessInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceExcessInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceExcessInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceExcessInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceExcessInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceExcessInput& in) const;
    double rateReserveByRoute(const AmerReinsuranceExcessInput& in) const;
    double rateLevy(const AmerReinsuranceExcessInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
