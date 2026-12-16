// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore premium inputs as supplied by the quoting front ends.
struct EmeaOffshorePremiumInput {
    std::string premium_no{};
    std::string offshore_ref{};
    double gross_amount{};
    double net_amount{};
    std::string created_ts{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string peril_code{};
};

/// EmeaOffshorePremiumRater loads emea offshore premium when the surveyor report arrives.
class EmeaOffshorePremiumRater {
public:
    explicit EmeaOffshorePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshorePremiumInput& in) const;
    double rateDiscountForTerm(const EmeaOffshorePremiumInput& in) const;
    double rateSurchargeByAge(const EmeaOffshorePremiumInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshorePremiumInput& in) const;
    double rateCommissionByAge(const EmeaOffshorePremiumInput& in) const;
    double rateLevyForPeril(const EmeaOffshorePremiumInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshorePremiumInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshorePremiumInput& in) const;
    double rateBrokerage(const EmeaOffshorePremiumInput& in) const;
    std::vector<std::string> validate(const EmeaOffshorePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
