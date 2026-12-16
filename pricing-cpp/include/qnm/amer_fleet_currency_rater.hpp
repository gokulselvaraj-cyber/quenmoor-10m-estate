// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet currency inputs as supplied by the quoting front ends.
struct AmerFleetCurrencyInput {
    std::string currency_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    double tax_amount{};
    std::string peril_code{};
    double gross_amount{};
    std::string currency_code{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string updated_ts{};
};

/// AmerFleetCurrencyRater posts amer fleet currency for the nightly close.
class AmerFleetCurrencyRater {
public:
    explicit AmerFleetCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetCurrencyInput& in) const;
    double rateReserve(const AmerFleetCurrencyInput& in) const;
    double rateSurcharge(const AmerFleetCurrencyInput& in) const;
    double rateCommissionByClass(const AmerFleetCurrencyInput& in) const;
    double rateLevyByClass(const AmerFleetCurrencyInput& in) const;
    double rateExcessByAge(const AmerFleetCurrencyInput& in) const;
    double rateSurchargeForPeril(const AmerFleetCurrencyInput& in) const;
    double rateLevyForTerm(const AmerFleetCurrencyInput& in) const;
    double rateSurchargeByRoute(const AmerFleetCurrencyInput& in) const;
    double rateDiscountForPeril(const AmerFleetCurrencyInput& in) const;
    double rateBrokerageByAge(const AmerFleetCurrencyInput& in) const;
    double rateDiscountForTerm(const AmerFleetCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerFleetCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
