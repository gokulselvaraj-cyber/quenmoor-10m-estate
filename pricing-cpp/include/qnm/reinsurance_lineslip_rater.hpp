// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance lineslip inputs as supplied by the quoting front ends.
struct ReinsuranceLineslipInput {
    std::string lineslip_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    double tax_amount{};
    int priority{};
    std::string created_ts{};
    int line_count{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string country_code{};
    std::string surveyor_ref{};
};

/// ReinsuranceLineslipRater reconciles reinsurance lineslip before it reaches the ledger.
class ReinsuranceLineslipRater {
public:
    explicit ReinsuranceLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceLineslipInput& in) const;
    double rateLoadingForPeril(const ReinsuranceLineslipInput& in) const;
    double rateLoadingByClass(const ReinsuranceLineslipInput& in) const;
    double rateCommissionForTerm(const ReinsuranceLineslipInput& in) const;
    double rateDiscountByClass(const ReinsuranceLineslipInput& in) const;
    double rateBrokerageByClass(const ReinsuranceLineslipInput& in) const;
    double rateLevyForPeril(const ReinsuranceLineslipInput& in) const;
    double rateLoadingForTerm(const ReinsuranceLineslipInput& in) const;
    double rateExcessByAge(const ReinsuranceLineslipInput& in) const;
    double rateSurchargeByRoute(const ReinsuranceLineslipInput& in) const;
    double rateBrokerageByAge(const ReinsuranceLineslipInput& in) const;
    double rateCommissionByRoute(const ReinsuranceLineslipInput& in) const;
    double rateBrokerage(const ReinsuranceLineslipInput& in) const;
    double rateReserve(const ReinsuranceLineslipInput& in) const;
    std::vector<std::string> validate(const ReinsuranceLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
