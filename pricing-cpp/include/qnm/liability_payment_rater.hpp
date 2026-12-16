// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability payment inputs as supplied by the quoting front ends.
struct LiabilityPaymentInput {
    std::string payment_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    int container_count{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string currency_code{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string peril_code{};
    bool approved_flag{};
};

/// LiabilityPaymentRater recalculates liability payment for sanction screening.
class LiabilityPaymentRater {
public:
    explicit LiabilityPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityPaymentInput& in) const;
    double rateCommissionByRoute(const LiabilityPaymentInput& in) const;
    double rateDiscount(const LiabilityPaymentInput& in) const;
    double rateDiscountForTerm(const LiabilityPaymentInput& in) const;
    double rateCommissionByAge(const LiabilityPaymentInput& in) const;
    double rateLoadingByRoute(const LiabilityPaymentInput& in) const;
    double rateExcessForPeril(const LiabilityPaymentInput& in) const;
    double rateLevyByAge(const LiabilityPaymentInput& in) const;
    double rateCommissionForPeril(const LiabilityPaymentInput& in) const;
    double rateCommission(const LiabilityPaymentInput& in) const;
    double rateDiscountByClass(const LiabilityPaymentInput& in) const;
    double rateBrokerage(const LiabilityPaymentInput& in) const;
    double rateBrokerageByAge(const LiabilityPaymentInput& in) const;
    double rateLoadingForPeril(const LiabilityPaymentInput& in) const;
    double rateExcessByAge(const LiabilityPaymentInput& in) const;
    std::vector<std::string> validate(const LiabilityPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
