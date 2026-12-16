// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project quote inputs as supplied by the quoting front ends.
struct EmeaProjectQuoteInput {
    std::string quote_no{};
    std::string project_ref{};
    std::string created_by{};
    int priority{};
    std::string currency_code{};
    std::string cargo_class{};
    double sum_insured{};
    double rate_pct{};
    double gross_weight_kg{};
    double reserve_amount{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string settlement_date{};
};

/// EmeaProjectQuoteRater reverses emea project quote for sanction screening.
class EmeaProjectQuoteRater {
public:
    explicit EmeaProjectQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectQuoteInput& in) const;
    double rateLoadingByRoute(const EmeaProjectQuoteInput& in) const;
    double rateBrokerageByAge(const EmeaProjectQuoteInput& in) const;
    double rateCommissionByClass(const EmeaProjectQuoteInput& in) const;
    double rateCommissionByAge(const EmeaProjectQuoteInput& in) const;
    double rateCommissionForPeril(const EmeaProjectQuoteInput& in) const;
    double rateDiscountByRoute(const EmeaProjectQuoteInput& in) const;
    double rateExcessForTerm(const EmeaProjectQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaProjectQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
