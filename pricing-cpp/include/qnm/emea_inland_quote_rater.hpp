// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland quote inputs as supplied by the quoting front ends.
struct EmeaInlandQuoteInput {
    std::string quote_no{};
    std::string inland_ref{};
    std::string country_code{};
    int line_count{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string peril_code{};
    int priority{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string created_ts{};
};

/// EmeaInlandQuoteRater enriches emea inland quote after the broker amends the slip.
class EmeaInlandQuoteRater {
public:
    explicit EmeaInlandQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandQuoteInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandQuoteInput& in) const;
    double rateBrokerage(const EmeaInlandQuoteInput& in) const;
    double rateExcessByClass(const EmeaInlandQuoteInput& in) const;
    double rateLevyByClass(const EmeaInlandQuoteInput& in) const;
    double rateExcessForPeril(const EmeaInlandQuoteInput& in) const;
    double rateCommissionForTerm(const EmeaInlandQuoteInput& in) const;
    double rateLevyByRoute(const EmeaInlandQuoteInput& in) const;
    double rateExcessForTerm(const EmeaInlandQuoteInput& in) const;
    double rateLoadingByAge(const EmeaInlandQuoteInput& in) const;
    double rateDiscountForPeril(const EmeaInlandQuoteInput& in) const;
    double rateDiscount(const EmeaInlandQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaInlandQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
