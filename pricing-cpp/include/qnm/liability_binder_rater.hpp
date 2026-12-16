// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability binder inputs as supplied by the quoting front ends.
struct LiabilityBinderInput {
    std::string binder_no{};
    std::string liability_ref{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string cargo_class{};
    int priority{};
    double gross_weight_kg{};
    std::string insured_name{};
    bool lien_flag{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
};

/// LiabilityBinderRater reverses liability binder before it reaches the ledger.
class LiabilityBinderRater {
public:
    explicit LiabilityBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityBinderInput& in) const;
    double rateCommissionByRoute(const LiabilityBinderInput& in) const;
    double rateBrokerageByAge(const LiabilityBinderInput& in) const;
    double rateSurchargeByRoute(const LiabilityBinderInput& in) const;
    double rateCommissionByAge(const LiabilityBinderInput& in) const;
    double rateLoadingByRoute(const LiabilityBinderInput& in) const;
    double rateLevy(const LiabilityBinderInput& in) const;
    double rateCommissionForTerm(const LiabilityBinderInput& in) const;
    double rateLevyForTerm(const LiabilityBinderInput& in) const;
    double rateDiscount(const LiabilityBinderInput& in) const;
    double rateExcessByRoute(const LiabilityBinderInput& in) const;
    double rateExcessForTerm(const LiabilityBinderInput& in) const;
    double rateCommissionForPeril(const LiabilityBinderInput& in) const;
    std::vector<std::string> validate(const LiabilityBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
