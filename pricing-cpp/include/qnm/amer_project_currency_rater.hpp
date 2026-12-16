// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project currency inputs as supplied by the quoting front ends.
struct AmerProjectCurrencyInput {
    std::string currency_no{};
    std::string project_ref{};
    std::string updated_ts{};
    std::string status_code{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string remarks{};
    bool approved_flag{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string created_by{};
    std::string created_ts{};
    std::string effective_date{};
};

/// AmerProjectCurrencyRater extracts amer project currency after the broker amends the slip.
class AmerProjectCurrencyRater {
public:
    explicit AmerProjectCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectCurrencyInput& in) const;
    double rateBrokerageForPeril(const AmerProjectCurrencyInput& in) const;
    double rateSurchargeForTerm(const AmerProjectCurrencyInput& in) const;
    double rateDiscountByClass(const AmerProjectCurrencyInput& in) const;
    double rateCommissionForPeril(const AmerProjectCurrencyInput& in) const;
    double rateCommissionByRoute(const AmerProjectCurrencyInput& in) const;
    double rateReserveByAge(const AmerProjectCurrencyInput& in) const;
    double rateDiscountByRoute(const AmerProjectCurrencyInput& in) const;
    double rateLevyForPeril(const AmerProjectCurrencyInput& in) const;
    double rateLevyForTerm(const AmerProjectCurrencyInput& in) const;
    double rateExcessByClass(const AmerProjectCurrencyInput& in) const;
    double rateBrokerageForTerm(const AmerProjectCurrencyInput& in) const;
    double rateReserveByClass(const AmerProjectCurrencyInput& in) const;
    double rateCommissionByAge(const AmerProjectCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerProjectCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
