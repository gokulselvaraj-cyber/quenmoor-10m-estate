// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland premium inputs as supplied by the quoting front ends.
struct GulfInlandPremiumInput {
    std::string premium_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    std::string insured_name{};
    double net_amount{};
    std::string currency_code{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string voyage_ref{};
};

/// GulfInlandPremiumRater reverses gulf inland premium when the vessel changes flag.
class GulfInlandPremiumRater {
public:
    explicit GulfInlandPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandPremiumInput& in) const;
    double rateExcessForTerm(const GulfInlandPremiumInput& in) const;
    double rateExcessByClass(const GulfInlandPremiumInput& in) const;
    double rateCommission(const GulfInlandPremiumInput& in) const;
    double rateReserveForPeril(const GulfInlandPremiumInput& in) const;
    double rateLevyByRoute(const GulfInlandPremiumInput& in) const;
    double rateSurchargeByRoute(const GulfInlandPremiumInput& in) const;
    double rateSurchargeByClass(const GulfInlandPremiumInput& in) const;
    double rateBrokerageForTerm(const GulfInlandPremiumInput& in) const;
    double rateDiscountByClass(const GulfInlandPremiumInput& in) const;
    double rateSurchargeByAge(const GulfInlandPremiumInput& in) const;
    std::vector<std::string> validate(const GulfInlandPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
