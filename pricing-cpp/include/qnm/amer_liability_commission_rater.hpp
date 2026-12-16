// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability commission inputs as supplied by the quoting front ends.
struct AmerLiabilityCommissionInput {
    std::string commission_no{};
    std::string liability_ref{};
    bool lien_flag{};
    double sum_insured{};
    bool approved_flag{};
    double rate_pct{};
    int container_count{};
    double gross_amount{};
    int quantity{};
    std::string contact_email{};
    std::string vessel_name{};
    double tax_amount{};
};

/// AmerLiabilityCommissionRater flags amer liability commission so finance can reconcile.
class AmerLiabilityCommissionRater {
public:
    explicit AmerLiabilityCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityCommissionInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityCommissionInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityCommissionInput& in) const;
    double rateLevyByAge(const AmerLiabilityCommissionInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityCommissionInput& in) const;
    double rateLevy(const AmerLiabilityCommissionInput& in) const;
    double rateExcessByRoute(const AmerLiabilityCommissionInput& in) const;
    double rateExcessByAge(const AmerLiabilityCommissionInput& in) const;
    double rateSurcharge(const AmerLiabilityCommissionInput& in) const;
    double rateDiscountByClass(const AmerLiabilityCommissionInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityCommissionInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilityCommissionInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityCommissionInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
