// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance slip inputs as supplied by the quoting front ends.
struct AmerReinsuranceSlipInput {
    std::string slip_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string settlement_date{};
};

/// AmerReinsuranceSlipRater archives amer reinsurance slip for the claims handler queue.
class AmerReinsuranceSlipRater {
public:
    explicit AmerReinsuranceSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceSlipInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceSlipInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceSlipInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceSlipInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceSlipInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceSlipInput& in) const;
    double rateSurcharge(const AmerReinsuranceSlipInput& in) const;
    double rateExcessForTerm(const AmerReinsuranceSlipInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceSlipInput& in) const;
    double rateLevyByClass(const AmerReinsuranceSlipInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceSlipInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
