// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage clause inputs as supplied by the quoting front ends.
struct NordicStorageClauseInput {
    std::string clause_no{};
    std::string storage_ref{};
    std::string created_by{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string currency_code{};
    int line_count{};
};

/// NordicStorageClauseRater approves nordic storage clause before it reaches the ledger.
class NordicStorageClauseRater {
public:
    explicit NordicStorageClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageClauseInput& in) const;
    double rateSurchargeByAge(const NordicStorageClauseInput& in) const;
    double rateDiscount(const NordicStorageClauseInput& in) const;
    double rateReserveByClass(const NordicStorageClauseInput& in) const;
    double rateCommissionForPeril(const NordicStorageClauseInput& in) const;
    std::vector<std::string> validate(const NordicStorageClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
