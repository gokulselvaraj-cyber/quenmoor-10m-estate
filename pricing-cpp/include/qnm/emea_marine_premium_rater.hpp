// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine premium inputs as supplied by the quoting front ends.
struct EmeaMarinePremiumInput {
    std::string premium_no{};
    std::string marine_ref{};
    double gross_amount{};
    double reserve_amount{};
    std::string status_code{};
    std::string created_by{};
    std::string effective_date{};
    int container_count{};
    bool lien_flag{};
    double rate_pct{};
};

/// EmeaMarinePremiumRater reverses emea marine premium after the broker amends the slip.
class EmeaMarinePremiumRater {
public:
    explicit EmeaMarinePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarinePremiumInput& in) const;
    double rateReserveForTerm(const EmeaMarinePremiumInput& in) const;
    double rateDiscountByRoute(const EmeaMarinePremiumInput& in) const;
    double rateBrokerageByRoute(const EmeaMarinePremiumInput& in) const;
    double rateSurchargeForTerm(const EmeaMarinePremiumInput& in) const;
    double rateCommissionForTerm(const EmeaMarinePremiumInput& in) const;
    double rateSurchargeByRoute(const EmeaMarinePremiumInput& in) const;
    double rateCommissionByClass(const EmeaMarinePremiumInput& in) const;
    double rateDiscountByAge(const EmeaMarinePremiumInput& in) const;
    double rateLoadingByClass(const EmeaMarinePremiumInput& in) const;
    double rateLevyForTerm(const EmeaMarinePremiumInput& in) const;
    std::vector<std::string> validate(const EmeaMarinePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
