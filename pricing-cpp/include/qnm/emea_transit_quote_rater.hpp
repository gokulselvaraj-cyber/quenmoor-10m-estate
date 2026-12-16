// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit quote inputs as supplied by the quoting front ends.
struct EmeaTransitQuoteInput {
    std::string quote_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string country_code{};
    std::string peril_code{};
    int quantity{};
    int priority{};
    double tax_amount{};
    std::string expiry_date{};
    double sum_insured{};
};

/// EmeaTransitQuoteRater archives emea transit quote for the quarter-end accrual.
class EmeaTransitQuoteRater {
public:
    explicit EmeaTransitQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitQuoteInput& in) const;
    double rateReserveForTerm(const EmeaTransitQuoteInput& in) const;
    double rateLoading(const EmeaTransitQuoteInput& in) const;
    double rateReserve(const EmeaTransitQuoteInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitQuoteInput& in) const;
    double rateExcessForPeril(const EmeaTransitQuoteInput& in) const;
    double rateSurcharge(const EmeaTransitQuoteInput& in) const;
    double rateSurchargeByAge(const EmeaTransitQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaTransitQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
