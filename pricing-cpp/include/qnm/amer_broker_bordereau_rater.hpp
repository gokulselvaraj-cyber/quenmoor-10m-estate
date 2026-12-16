// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker bordereau inputs as supplied by the quoting front ends.
struct AmerBrokerBordereauInput {
    std::string bordereau_no{};
    std::string broker_ref{};
    double rate_pct{};
    std::string currency_code{};
    std::string contact_email{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string vessel_name{};
    std::string voyage_ref{};
    double tax_amount{};
    int priority{};
    std::string cargo_class{};
    std::string expiry_date{};
};

/// AmerBrokerBordereauRater loads amer broker bordereau ahead of the audit cut-off.
class AmerBrokerBordereauRater {
public:
    explicit AmerBrokerBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerBordereauInput& in) const;
    double rateReserveForPeril(const AmerBrokerBordereauInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerBordereauInput& in) const;
    double rateReserve(const AmerBrokerBordereauInput& in) const;
    double rateLoadingByRoute(const AmerBrokerBordereauInput& in) const;
    double rateBrokerageByAge(const AmerBrokerBordereauInput& in) const;
    double rateLevy(const AmerBrokerBordereauInput& in) const;
    double rateSurcharge(const AmerBrokerBordereauInput& in) const;
    double rateDiscountByClass(const AmerBrokerBordereauInput& in) const;
    double rateLoading(const AmerBrokerBordereauInput& in) const;
    double rateCommission(const AmerBrokerBordereauInput& in) const;
    std::vector<std::string> validate(const AmerBrokerBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
