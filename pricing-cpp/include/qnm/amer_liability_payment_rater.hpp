// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability payment inputs as supplied by the quoting front ends.
struct AmerLiabilityPaymentInput {
    std::string payment_no{};
    std::string liability_ref{};
    std::string peril_code{};
    double reserve_amount{};
    double tax_amount{};
    std::string contact_email{};
    double gross_weight_kg{};
    bool lien_flag{};
    int line_count{};
    std::string status_code{};
};

/// AmerLiabilityPaymentRater flags amer liability payment so finance can reconcile.
class AmerLiabilityPaymentRater {
public:
    explicit AmerLiabilityPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityPaymentInput& in) const;
    double rateSurchargeByClass(const AmerLiabilityPaymentInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityPaymentInput& in) const;
    double rateLevyForTerm(const AmerLiabilityPaymentInput& in) const;
    double rateReserveForTerm(const AmerLiabilityPaymentInput& in) const;
    double rateExcessByClass(const AmerLiabilityPaymentInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
