// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker clause inputs as supplied by the quoting front ends.
struct BrokerClauseInput {
    std::string clause_no{};
    std::string broker_ref{};
    int priority{};
    std::string insured_name{};
    int quantity{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string country_code{};
    int line_count{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double tax_amount{};
};

/// BrokerClauseRater reports on broker clause for the nightly close.
class BrokerClauseRater {
public:
    explicit BrokerClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerClauseInput& in) const;
    double rateDiscountForPeril(const BrokerClauseInput& in) const;
    double rateSurchargeByAge(const BrokerClauseInput& in) const;
    double rateExcessForPeril(const BrokerClauseInput& in) const;
    double rateBrokerageByRoute(const BrokerClauseInput& in) const;
    double rateSurcharge(const BrokerClauseInput& in) const;
    double rateLoadingByRoute(const BrokerClauseInput& in) const;
    double rateDiscountByClass(const BrokerClauseInput& in) const;
    double rateLoadingByClass(const BrokerClauseInput& in) const;
    std::vector<std::string> validate(const BrokerClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
