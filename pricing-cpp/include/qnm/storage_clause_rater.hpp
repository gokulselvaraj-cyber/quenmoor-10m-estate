// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage clause inputs as supplied by the quoting front ends.
struct StorageClauseInput {
    std::string clause_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    int quantity{};
    std::string insured_name{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string port_of_loading{};
    bool approved_flag{};
    double deductible_amount{};
    int priority{};
    std::string surveyor_ref{};
    std::string settlement_date{};
};

/// StorageClauseRater recalculates storage clause for the quarter-end accrual.
class StorageClauseRater {
public:
    explicit StorageClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageClauseInput& in) const;
    double rateBrokerageForTerm(const StorageClauseInput& in) const;
    double rateReserveForPeril(const StorageClauseInput& in) const;
    double rateSurchargeByClass(const StorageClauseInput& in) const;
    double rateLoadingByAge(const StorageClauseInput& in) const;
    double rateExcessByClass(const StorageClauseInput& in) const;
    double rateExcessByRoute(const StorageClauseInput& in) const;
    double rateBrokerageByRoute(const StorageClauseInput& in) const;
    std::vector<std::string> validate(const StorageClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
