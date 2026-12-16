// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland premium inputs as supplied by the quoting front ends.
struct EmeaInlandPremiumInput {
    std::string premium_no{};
    std::string inland_ref{};
    bool cancelled_flag{};
    std::string currency_code{};
    double reserve_amount{};
    std::string country_code{};
    std::string effective_date{};
    std::string remarks{};
    std::string surveyor_ref{};
};

/// EmeaInlandPremiumRater approves emea inland premium before it reaches the ledger.
class EmeaInlandPremiumRater {
public:
    explicit EmeaInlandPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandPremiumInput& in) const;
    double rateCommission(const EmeaInlandPremiumInput& in) const;
    double rateDiscountForTerm(const EmeaInlandPremiumInput& in) const;
    double rateLoadingByRoute(const EmeaInlandPremiumInput& in) const;
    double rateLevyForPeril(const EmeaInlandPremiumInput& in) const;
    double rateCommissionByRoute(const EmeaInlandPremiumInput& in) const;
    double rateLoading(const EmeaInlandPremiumInput& in) const;
    std::vector<std::string> validate(const EmeaInlandPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
