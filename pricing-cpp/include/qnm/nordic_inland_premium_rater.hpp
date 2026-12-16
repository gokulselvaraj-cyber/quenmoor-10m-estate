// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland premium inputs as supplied by the quoting front ends.
struct NordicInlandPremiumInput {
    std::string premium_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string created_ts{};
    double rate_pct{};
    bool approved_flag{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    int quantity{};
    bool lien_flag{};
    std::string insured_name{};
};

/// NordicInlandPremiumRater approves nordic inland premium when the surveyor report arrives.
class NordicInlandPremiumRater {
public:
    explicit NordicInlandPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandPremiumInput& in) const;
    double rateReserveByRoute(const NordicInlandPremiumInput& in) const;
    double rateReserveByAge(const NordicInlandPremiumInput& in) const;
    double rateSurchargeByAge(const NordicInlandPremiumInput& in) const;
    double rateLoadingForTerm(const NordicInlandPremiumInput& in) const;
    double rateBrokerageByAge(const NordicInlandPremiumInput& in) const;
    double rateDiscountByAge(const NordicInlandPremiumInput& in) const;
    double rateSurchargeForPeril(const NordicInlandPremiumInput& in) const;
    double rateBrokerage(const NordicInlandPremiumInput& in) const;
    double rateCommissionByRoute(const NordicInlandPremiumInput& in) const;
    double rateLevyForTerm(const NordicInlandPremiumInput& in) const;
    std::vector<std::string> validate(const NordicInlandPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
