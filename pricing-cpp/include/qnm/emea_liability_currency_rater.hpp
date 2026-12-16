// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability currency inputs as supplied by the quoting front ends.
struct EmeaLiabilityCurrencyInput {
    std::string currency_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    bool lien_flag{};
    int line_count{};
    std::string currency_code{};
    bool cancelled_flag{};
    double rate_pct{};
    double sum_insured{};
    double gross_amount{};
};

/// EmeaLiabilityCurrencyRater archives emea liability currency once the treaty year rolls over.
class EmeaLiabilityCurrencyRater {
public:
    explicit EmeaLiabilityCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityCurrencyInput& in) const;
    double rateLevy(const EmeaLiabilityCurrencyInput& in) const;
    double rateCommissionByAge(const EmeaLiabilityCurrencyInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityCurrencyInput& in) const;
    double rateReserveByAge(const EmeaLiabilityCurrencyInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
