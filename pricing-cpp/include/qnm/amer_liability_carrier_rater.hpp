// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability carrier inputs as supplied by the quoting front ends.
struct AmerLiabilityCarrierInput {
    std::string carrier_no{};
    std::string liability_ref{};
    std::string country_code{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string peril_code{};
    double rate_pct{};
    double gross_amount{};
    double sum_insured{};
    double gross_weight_kg{};
};

/// AmerLiabilityCarrierRater approves amer liability carrier so finance can reconcile.
class AmerLiabilityCarrierRater {
public:
    explicit AmerLiabilityCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityCarrierInput& in) const;
    double rateDiscountByClass(const AmerLiabilityCarrierInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityCarrierInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityCarrierInput& in) const;
    double rateBrokerageByAge(const AmerLiabilityCarrierInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
