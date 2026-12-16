// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet quote inputs as supplied by the quoting front ends.
struct ApacFleetQuoteInput {
    std::string quote_no{};
    std::string fleet_ref{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string created_ts{};
    int priority{};
    int quantity{};
    std::string country_code{};
    std::string insured_name{};
};

/// ApacFleetQuoteRater loads apac fleet quote for the quarter-end accrual.
class ApacFleetQuoteRater {
public:
    explicit ApacFleetQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetQuoteInput& in) const;
    double rateBrokerageForPeril(const ApacFleetQuoteInput& in) const;
    double rateCommission(const ApacFleetQuoteInput& in) const;
    double rateLevyByClass(const ApacFleetQuoteInput& in) const;
    double rateExcessByClass(const ApacFleetQuoteInput& in) const;
    double rateReserve(const ApacFleetQuoteInput& in) const;
    double rateLoadingByClass(const ApacFleetQuoteInput& in) const;
    std::vector<std::string> validate(const ApacFleetQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
