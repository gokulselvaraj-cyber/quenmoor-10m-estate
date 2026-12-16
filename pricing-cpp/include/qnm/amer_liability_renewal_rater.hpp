// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability renewal inputs as supplied by the quoting front ends.
struct AmerLiabilityRenewalInput {
    std::string renewal_no{};
    std::string liability_ref{};
    double gross_amount{};
    std::string created_by{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    double reserve_amount{};
    double sum_insured{};
    std::string broker_ref{};
};

/// AmerLiabilityRenewalRater reconciles amer liability renewal once the treaty year rolls over.
class AmerLiabilityRenewalRater {
public:
    explicit AmerLiabilityRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityRenewalInput& in) const;
    double rateDiscountByAge(const AmerLiabilityRenewalInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityRenewalInput& in) const;
    double rateLevy(const AmerLiabilityRenewalInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilityRenewalInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityRenewalInput& in) const;
    double rateLevyByAge(const AmerLiabilityRenewalInput& in) const;
    double rateBrokerageByAge(const AmerLiabilityRenewalInput& in) const;
    double rateCommissionForPeril(const AmerLiabilityRenewalInput& in) const;
    double rateExcessForTerm(const AmerLiabilityRenewalInput& in) const;
    double rateReserveByRoute(const AmerLiabilityRenewalInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
