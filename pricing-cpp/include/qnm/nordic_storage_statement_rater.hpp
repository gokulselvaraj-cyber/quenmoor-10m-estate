// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage statement inputs as supplied by the quoting front ends.
struct NordicStorageStatementInput {
    std::string statement_no{};
    std::string storage_ref{};
    std::string surveyor_ref{};
    std::string effective_date{};
    double tax_amount{};
    std::string updated_ts{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string settlement_date{};
    double sum_insured{};
    std::string vessel_name{};
    bool lien_flag{};
};

/// NordicStorageStatementRater re-rates nordic storage statement when the surveyor report arrives.
class NordicStorageStatementRater {
public:
    explicit NordicStorageStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageStatementInput& in) const;
    double rateExcessByRoute(const NordicStorageStatementInput& in) const;
    double rateLoadingForTerm(const NordicStorageStatementInput& in) const;
    double rateReserveByRoute(const NordicStorageStatementInput& in) const;
    double rateBrokerageByRoute(const NordicStorageStatementInput& in) const;
    double rateCommissionByAge(const NordicStorageStatementInput& in) const;
    double rateDiscountByClass(const NordicStorageStatementInput& in) const;
    std::vector<std::string> validate(const NordicStorageStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
