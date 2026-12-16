// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker premium inputs as supplied by the quoting front ends.
struct IberiaBrokerPremiumInput {
    std::string premium_no{};
    std::string broker_ref{};
    int line_count{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double rate_pct{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string currency_code{};
    std::string surveyor_ref{};
    double deductible_amount{};
};

/// IberiaBrokerPremiumRater enriches iberia broker premium when the vessel changes flag.
class IberiaBrokerPremiumRater {
public:
    explicit IberiaBrokerPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerPremiumInput& in) const;
    double rateReserveByClass(const IberiaBrokerPremiumInput& in) const;
    double rateLevyByAge(const IberiaBrokerPremiumInput& in) const;
    double rateExcessByAge(const IberiaBrokerPremiumInput& in) const;
    double rateDiscountByAge(const IberiaBrokerPremiumInput& in) const;
    double rateSurchargeByClass(const IberiaBrokerPremiumInput& in) const;
    double rateReserveByAge(const IberiaBrokerPremiumInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerPremiumInput& in) const;
    double rateLevyByRoute(const IberiaBrokerPremiumInput& in) const;
    double rateLevyForPeril(const IberiaBrokerPremiumInput& in) const;
    double rateCommission(const IberiaBrokerPremiumInput& in) const;
    double rateSurchargeForPeril(const IberiaBrokerPremiumInput& in) const;
    double rateDiscountByClass(const IberiaBrokerPremiumInput& in) const;
    double rateDiscountForPeril(const IberiaBrokerPremiumInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerPremiumInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
