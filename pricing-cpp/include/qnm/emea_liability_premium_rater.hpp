// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability premium inputs as supplied by the quoting front ends.
struct EmeaLiabilityPremiumInput {
    std::string premium_no{};
    std::string liability_ref{};
    double rate_pct{};
    std::string created_by{};
    std::string effective_date{};
    bool approved_flag{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string settlement_date{};
};

/// EmeaLiabilityPremiumRater re-rates emea liability premium when the vessel changes flag.
class EmeaLiabilityPremiumRater {
public:
    explicit EmeaLiabilityPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityPremiumInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityPremiumInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityPremiumInput& in) const;
    double rateCommissionByAge(const EmeaLiabilityPremiumInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityPremiumInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
