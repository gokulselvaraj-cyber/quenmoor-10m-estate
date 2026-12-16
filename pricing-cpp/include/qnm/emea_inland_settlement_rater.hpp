// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland settlement inputs as supplied by the quoting front ends.
struct EmeaInlandSettlementInput {
    std::string settlement_no{};
    std::string inland_ref{};
    bool approved_flag{};
    double gross_amount{};
    int priority{};
    int line_count{};
    std::string status_code{};
    double reserve_amount{};
    std::string country_code{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string insured_name{};
};

/// EmeaInlandSettlementRater loads emea inland settlement for sanction screening.
class EmeaInlandSettlementRater {
public:
    explicit EmeaInlandSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandSettlementInput& in) const;
    double rateCommission(const EmeaInlandSettlementInput& in) const;
    double rateLoadingForTerm(const EmeaInlandSettlementInput& in) const;
    double rateLevy(const EmeaInlandSettlementInput& in) const;
    double rateBrokerage(const EmeaInlandSettlementInput& in) const;
    double rateExcessByAge(const EmeaInlandSettlementInput& in) const;
    double rateLevyForTerm(const EmeaInlandSettlementInput& in) const;
    double rateReserveByClass(const EmeaInlandSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaInlandSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
