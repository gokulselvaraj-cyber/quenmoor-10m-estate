// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland currency inputs as supplied by the quoting front ends.
struct AmerInlandCurrencyInput {
    std::string currency_no{};
    std::string inland_ref{};
    std::string updated_ts{};
    std::string insured_name{};
    double deductible_amount{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string settlement_date{};
    int line_count{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string contact_email{};
    std::string port_of_discharge{};
};

/// AmerInlandCurrencyRater loads amer inland currency when the vessel changes flag.
class AmerInlandCurrencyRater {
public:
    explicit AmerInlandCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandCurrencyInput& in) const;
    double rateExcessByAge(const AmerInlandCurrencyInput& in) const;
    double rateLevyByClass(const AmerInlandCurrencyInput& in) const;
    double rateBrokerageForTerm(const AmerInlandCurrencyInput& in) const;
    double rateExcessForPeril(const AmerInlandCurrencyInput& in) const;
    double rateLevy(const AmerInlandCurrencyInput& in) const;
    double rateExcessByClass(const AmerInlandCurrencyInput& in) const;
    double rateLoadingByRoute(const AmerInlandCurrencyInput& in) const;
    double rateLoadingForPeril(const AmerInlandCurrencyInput& in) const;
    double rateBrokerageForPeril(const AmerInlandCurrencyInput& in) const;
    double rateBrokerageByClass(const AmerInlandCurrencyInput& in) const;
    double rateBrokerageByRoute(const AmerInlandCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerInlandCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
