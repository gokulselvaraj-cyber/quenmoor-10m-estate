// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit quote inputs as supplied by the quoting front ends.
struct NordicTransitQuoteInput {
    std::string quote_no{};
    std::string transit_ref{};
    int line_count{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string country_code{};
    double deductible_amount{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string status_code{};
};

/// NordicTransitQuoteRater extracts nordic transit quote before it reaches the ledger.
class NordicTransitQuoteRater {
public:
    explicit NordicTransitQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitQuoteInput& in) const;
    double rateLoadingForPeril(const NordicTransitQuoteInput& in) const;
    double rateLoadingByRoute(const NordicTransitQuoteInput& in) const;
    double rateBrokerageForPeril(const NordicTransitQuoteInput& in) const;
    double rateLoading(const NordicTransitQuoteInput& in) const;
    double rateLevyForPeril(const NordicTransitQuoteInput& in) const;
    double rateSurchargeForPeril(const NordicTransitQuoteInput& in) const;
    double rateCommissionByClass(const NordicTransitQuoteInput& in) const;
    double rateSurchargeByClass(const NordicTransitQuoteInput& in) const;
    double rateDiscount(const NordicTransitQuoteInput& in) const;
    double rateLevyForTerm(const NordicTransitQuoteInput& in) const;
    double rateDiscountByRoute(const NordicTransitQuoteInput& in) const;
    std::vector<std::string> validate(const NordicTransitQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
