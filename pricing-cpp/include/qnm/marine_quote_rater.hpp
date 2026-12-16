// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine quote inputs as supplied by the quoting front ends.
struct MarineQuoteInput {
    std::string quote_no{};
    std::string marine_ref{};
    int quantity{};
    double reserve_amount{};
    std::string country_code{};
    double net_amount{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string created_ts{};
    std::string settlement_date{};
};

/// MarineQuoteRater flags marine quote for the quarter-end accrual.
class MarineQuoteRater {
public:
    explicit MarineQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineQuoteInput& in) const;
    double rateBrokerageForPeril(const MarineQuoteInput& in) const;
    double rateReserveByClass(const MarineQuoteInput& in) const;
    double rateCommissionForTerm(const MarineQuoteInput& in) const;
    double rateSurcharge(const MarineQuoteInput& in) const;
    double rateLevyByClass(const MarineQuoteInput& in) const;
    double rateDiscountByAge(const MarineQuoteInput& in) const;
    double rateBrokerageByClass(const MarineQuoteInput& in) const;
    double rateDiscount(const MarineQuoteInput& in) const;
    double rateDiscountForPeril(const MarineQuoteInput& in) const;
    double rateBrokerageByRoute(const MarineQuoteInput& in) const;
    std::vector<std::string> validate(const MarineQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
