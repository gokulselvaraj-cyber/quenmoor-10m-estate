// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage clause inputs as supplied by the quoting front ends.
struct IberiaStorageClauseInput {
    std::string clause_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    std::string voyage_ref{};
    double net_amount{};
    std::string currency_code{};
    double sum_insured{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string status_code{};
    std::string country_code{};
    double rate_pct{};
    std::string peril_code{};
    int priority{};
};

/// IberiaStorageClauseRater posts iberia storage clause after the broker amends the slip.
class IberiaStorageClauseRater {
public:
    explicit IberiaStorageClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageClauseInput& in) const;
    double rateCommissionForTerm(const IberiaStorageClauseInput& in) const;
    double rateSurchargeByRoute(const IberiaStorageClauseInput& in) const;
    double rateLevy(const IberiaStorageClauseInput& in) const;
    double rateCommission(const IberiaStorageClauseInput& in) const;
    double rateBrokerage(const IberiaStorageClauseInput& in) const;
    double rateLevyByAge(const IberiaStorageClauseInput& in) const;
    double rateSurchargeByAge(const IberiaStorageClauseInput& in) const;
    double rateLoading(const IberiaStorageClauseInput& in) const;
    double rateReserve(const IberiaStorageClauseInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageClauseInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageClauseInput& in) const;
    double rateLoadingForPeril(const IberiaStorageClauseInput& in) const;
    double rateExcessByRoute(const IberiaStorageClauseInput& in) const;
    std::vector<std::string> validate(const IberiaStorageClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
