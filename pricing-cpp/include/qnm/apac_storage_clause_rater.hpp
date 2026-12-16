// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage clause inputs as supplied by the quoting front ends.
struct ApacStorageClauseInput {
    std::string clause_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    int line_count{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string status_code{};
    int container_count{};
    double sum_insured{};
    std::string broker_ref{};
};

/// ApacStorageClauseRater approves apac storage clause for the monthly bordereau.
class ApacStorageClauseRater {
public:
    explicit ApacStorageClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageClauseInput& in) const;
    double rateBrokerage(const ApacStorageClauseInput& in) const;
    double rateReserveForPeril(const ApacStorageClauseInput& in) const;
    double rateDiscountByRoute(const ApacStorageClauseInput& in) const;
    double rateReserveByClass(const ApacStorageClauseInput& in) const;
    double rateLoadingByRoute(const ApacStorageClauseInput& in) const;
    double rateReserveByAge(const ApacStorageClauseInput& in) const;
    double rateCommission(const ApacStorageClauseInput& in) const;
    double rateBrokerageByRoute(const ApacStorageClauseInput& in) const;
    std::vector<std::string> validate(const ApacStorageClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
