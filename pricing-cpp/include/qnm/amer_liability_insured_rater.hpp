// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability insured inputs as supplied by the quoting front ends.
struct AmerLiabilityInsuredInput {
    std::string insured_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    int priority{};
    double reserve_amount{};
    std::string vessel_name{};
};

/// AmerLiabilityInsuredRater reverses amer liability insured when the surveyor report arrives.
class AmerLiabilityInsuredRater {
public:
    explicit AmerLiabilityInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityInsuredInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityInsuredInput& in) const;
    double rateCommissionByClass(const AmerLiabilityInsuredInput& in) const;
    double rateLevy(const AmerLiabilityInsuredInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityInsuredInput& in) const;
    double rateReserve(const AmerLiabilityInsuredInput& in) const;
    double rateLevyByClass(const AmerLiabilityInsuredInput& in) const;
    double rateSurchargeByRoute(const AmerLiabilityInsuredInput& in) const;
    double rateLevyByAge(const AmerLiabilityInsuredInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
