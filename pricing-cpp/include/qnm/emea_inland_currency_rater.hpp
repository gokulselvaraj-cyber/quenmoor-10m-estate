// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland currency inputs as supplied by the quoting front ends.
struct EmeaInlandCurrencyInput {
    std::string currency_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double exposure_amount{};
};

/// EmeaInlandCurrencyRater archives emea inland currency for sanction screening.
class EmeaInlandCurrencyRater {
public:
    explicit EmeaInlandCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandCurrencyInput& in) const;
    double rateLevy(const EmeaInlandCurrencyInput& in) const;
    double rateLoadingForTerm(const EmeaInlandCurrencyInput& in) const;
    double rateSurchargeByClass(const EmeaInlandCurrencyInput& in) const;
    double rateExcessByClass(const EmeaInlandCurrencyInput& in) const;
    double rateSurchargeByAge(const EmeaInlandCurrencyInput& in) const;
    double rateLoadingByClass(const EmeaInlandCurrencyInput& in) const;
    double rateReserveByClass(const EmeaInlandCurrencyInput& in) const;
    double rateSurchargeByRoute(const EmeaInlandCurrencyInput& in) const;
    double rateCommissionByAge(const EmeaInlandCurrencyInput& in) const;
    double rateLevyForTerm(const EmeaInlandCurrencyInput& in) const;
    double rateReserveForTerm(const EmeaInlandCurrencyInput& in) const;
    double rateCommissionForTerm(const EmeaInlandCurrencyInput& in) const;
    double rateReserve(const EmeaInlandCurrencyInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaInlandCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
