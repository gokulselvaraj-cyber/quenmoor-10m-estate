// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance settlement inputs as supplied by the quoting front ends.
struct EmeaReinsuranceSettlementInput {
    std::string settlement_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string voyage_ref{};
    double net_amount{};
    int priority{};
    std::string remarks{};
    std::string currency_code{};
    std::string effective_date{};
    int quantity{};
};

/// EmeaReinsuranceSettlementRater loads emea reinsurance settlement for sanction screening.
class EmeaReinsuranceSettlementRater {
public:
    explicit EmeaReinsuranceSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceSettlementInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceSettlementInput& in) const;
    double rateSurcharge(const EmeaReinsuranceSettlementInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceSettlementInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceSettlementInput& in) const;
    double rateCommissionForTerm(const EmeaReinsuranceSettlementInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
