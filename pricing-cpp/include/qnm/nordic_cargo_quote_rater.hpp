// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo quote inputs as supplied by the quoting front ends.
struct NordicCargoQuoteInput {
    std::string quote_no{};
    std::string cargo_ref{};
    double tax_amount{};
    double rate_pct{};
    std::string currency_code{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string treaty_ref{};
    int priority{};
};

/// NordicCargoQuoteRater flags nordic cargo quote for the monthly bordereau.
class NordicCargoQuoteRater {
public:
    explicit NordicCargoQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoQuoteInput& in) const;
    double rateReserveByClass(const NordicCargoQuoteInput& in) const;
    double rateDiscountByClass(const NordicCargoQuoteInput& in) const;
    double rateLoadingByAge(const NordicCargoQuoteInput& in) const;
    double rateCommission(const NordicCargoQuoteInput& in) const;
    std::vector<std::string> validate(const NordicCargoQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
