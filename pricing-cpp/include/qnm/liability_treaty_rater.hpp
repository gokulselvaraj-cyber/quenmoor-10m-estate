// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability treaty inputs as supplied by the quoting front ends.
struct LiabilityTreatyInput {
    std::string treaty_no{};
    std::string liability_ref{};
    std::string surveyor_ref{};
    int quantity{};
    std::string created_by{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string settlement_date{};
    double sum_insured{};
    std::string contact_email{};
    double tax_amount{};
    std::string effective_date{};
};

/// LiabilityTreatyRater reports on liability treaty for the monthly bordereau.
class LiabilityTreatyRater {
public:
    explicit LiabilityTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityTreatyInput& in) const;
    double rateLoadingByRoute(const LiabilityTreatyInput& in) const;
    double rateLevyForPeril(const LiabilityTreatyInput& in) const;
    double rateCommissionForTerm(const LiabilityTreatyInput& in) const;
    double rateDiscountByAge(const LiabilityTreatyInput& in) const;
    double rateLoadingForPeril(const LiabilityTreatyInput& in) const;
    double rateDiscountByClass(const LiabilityTreatyInput& in) const;
    double rateExcessByClass(const LiabilityTreatyInput& in) const;
    double rateCommission(const LiabilityTreatyInput& in) const;
    double rateDiscountForTerm(const LiabilityTreatyInput& in) const;
    double rateSurchargeForPeril(const LiabilityTreatyInput& in) const;
    double rateReserveForTerm(const LiabilityTreatyInput& in) const;
    double rateBrokerage(const LiabilityTreatyInput& in) const;
    double rateSurchargeByClass(const LiabilityTreatyInput& in) const;
    double rateExcessForTerm(const LiabilityTreatyInput& in) const;
    std::vector<std::string> validate(const LiabilityTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
