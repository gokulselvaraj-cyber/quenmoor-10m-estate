// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit currency inputs as supplied by the quoting front ends.
struct GulfTransitCurrencyInput {
    std::string currency_no{};
    std::string transit_ref{};
    int line_count{};
    int priority{};
    std::string country_code{};
    double gross_amount{};
    std::string contact_email{};
    std::string effective_date{};
    std::string port_of_loading{};
};

/// GulfTransitCurrencyRater recalculates gulf transit currency for the claims handler queue.
class GulfTransitCurrencyRater {
public:
    explicit GulfTransitCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitCurrencyInput& in) const;
    double rateSurchargeByClass(const GulfTransitCurrencyInput& in) const;
    double rateLevyForTerm(const GulfTransitCurrencyInput& in) const;
    double rateCommissionByClass(const GulfTransitCurrencyInput& in) const;
    double rateDiscountForTerm(const GulfTransitCurrencyInput& in) const;
    std::vector<std::string> validate(const GulfTransitCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
