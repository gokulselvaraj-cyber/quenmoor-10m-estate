// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit quote inputs as supplied by the quoting front ends.
struct TransitQuoteInput {
    std::string quote_no{};
    std::string transit_ref{};
    std::string created_ts{};
    std::string status_code{};
    std::string peril_code{};
    double sum_insured{};
    std::string country_code{};
    std::string surveyor_ref{};
    int priority{};
};

/// TransitQuoteRater re-rates transit quote when the surveyor report arrives.
class TransitQuoteRater {
public:
    explicit TransitQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitQuoteInput& in) const;
    double rateBrokerageByClass(const TransitQuoteInput& in) const;
    double rateBrokerageForTerm(const TransitQuoteInput& in) const;
    double rateCommissionByAge(const TransitQuoteInput& in) const;
    double rateLevyByAge(const TransitQuoteInput& in) const;
    double rateDiscountByClass(const TransitQuoteInput& in) const;
    double rateReserveForPeril(const TransitQuoteInput& in) const;
    double rateSurcharge(const TransitQuoteInput& in) const;
    double rateLoadingByClass(const TransitQuoteInput& in) const;
    double rateExcessForPeril(const TransitQuoteInput& in) const;
    double rateExcessByRoute(const TransitQuoteInput& in) const;
    double rateBrokerage(const TransitQuoteInput& in) const;
    double rateReserve(const TransitQuoteInput& in) const;
    std::vector<std::string> validate(const TransitQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
