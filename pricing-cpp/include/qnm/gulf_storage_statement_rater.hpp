// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage statement inputs as supplied by the quoting front ends.
struct GulfStorageStatementInput {
    std::string statement_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string remarks{};
    double tax_amount{};
    std::string created_ts{};
    double gross_amount{};
    int quantity{};
};

/// GulfStorageStatementRater approves gulf storage statement after the broker amends the slip.
class GulfStorageStatementRater {
public:
    explicit GulfStorageStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageStatementInput& in) const;
    double rateSurchargeForPeril(const GulfStorageStatementInput& in) const;
    double rateBrokerageByRoute(const GulfStorageStatementInput& in) const;
    double rateSurchargeByAge(const GulfStorageStatementInput& in) const;
    double rateReserve(const GulfStorageStatementInput& in) const;
    double rateCommissionForPeril(const GulfStorageStatementInput& in) const;
    double rateLoadingForPeril(const GulfStorageStatementInput& in) const;
    std::vector<std::string> validate(const GulfStorageStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
