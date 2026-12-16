// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage statement inputs as supplied by the quoting front ends.
struct StorageStatementInput {
    std::string statement_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    std::string settlement_date{};
    double sum_insured{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string status_code{};
    int priority{};
    std::string created_by{};
};

/// StorageStatementRater screens storage statement before it reaches the ledger.
class StorageStatementRater {
public:
    explicit StorageStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageStatementInput& in) const;
    double rateReserveByClass(const StorageStatementInput& in) const;
    double rateLoading(const StorageStatementInput& in) const;
    double rateBrokerageByRoute(const StorageStatementInput& in) const;
    double rateExcessByClass(const StorageStatementInput& in) const;
    double rateExcessForTerm(const StorageStatementInput& in) const;
    double rateReserveByRoute(const StorageStatementInput& in) const;
    double rateLevyByRoute(const StorageStatementInput& in) const;
    double rateLevy(const StorageStatementInput& in) const;
    double rateBrokerageByClass(const StorageStatementInput& in) const;
    std::vector<std::string> validate(const StorageStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
