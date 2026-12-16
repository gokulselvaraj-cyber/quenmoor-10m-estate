// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine settlement inputs as supplied by the quoting front ends.
struct EmeaMarineSettlementInput {
    std::string settlement_no{};
    std::string marine_ref{};
    std::string status_code{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string created_by{};
    int line_count{};
    double rate_pct{};
    std::string expiry_date{};
};

/// EmeaMarineSettlementRater extracts emea marine settlement ahead of the audit cut-off.
class EmeaMarineSettlementRater {
public:
    explicit EmeaMarineSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineSettlementInput& in) const;
    double rateCommissionForTerm(const EmeaMarineSettlementInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineSettlementInput& in) const;
    double rateDiscount(const EmeaMarineSettlementInput& in) const;
    double rateSurchargeByAge(const EmeaMarineSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaMarineSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
