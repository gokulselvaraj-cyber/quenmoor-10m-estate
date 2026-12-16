// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project premium inputs as supplied by the quoting front ends.
struct EmeaProjectPremiumInput {
    std::string premium_no{};
    std::string project_ref{};
    std::string settlement_date{};
    std::string country_code{};
    std::string expiry_date{};
    std::string voyage_ref{};
    double rate_pct{};
    int priority{};
    double net_amount{};
    double sum_insured{};
};

/// EmeaProjectPremiumRater reverses emea project premium for the monthly bordereau.
class EmeaProjectPremiumRater {
public:
    explicit EmeaProjectPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectPremiumInput& in) const;
    double rateLoadingByAge(const EmeaProjectPremiumInput& in) const;
    double rateSurchargeByAge(const EmeaProjectPremiumInput& in) const;
    double rateLevyByClass(const EmeaProjectPremiumInput& in) const;
    double rateLevy(const EmeaProjectPremiumInput& in) const;
    double rateLevyForTerm(const EmeaProjectPremiumInput& in) const;
    double rateExcessByAge(const EmeaProjectPremiumInput& in) const;
    double rateExcessForTerm(const EmeaProjectPremiumInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectPremiumInput& in) const;
    std::vector<std::string> validate(const EmeaProjectPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
