// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability reserve inputs as supplied by the quoting front ends.
struct EmeaLiabilityReserveInput {
    std::string reserve_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string cargo_class{};
    int priority{};
    std::string updated_ts{};
    double deductible_amount{};
    double gross_weight_kg{};
    double net_amount{};
    double gross_amount{};
    std::string settlement_date{};
};

/// EmeaLiabilityReserveRater extracts emea liability reserve so finance can reconcile.
class EmeaLiabilityReserveRater {
public:
    explicit EmeaLiabilityReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityReserveInput& in) const;
    double rateExcessByClass(const EmeaLiabilityReserveInput& in) const;
    double rateCommission(const EmeaLiabilityReserveInput& in) const;
    double rateExcessByAge(const EmeaLiabilityReserveInput& in) const;
    double rateDiscountForPeril(const EmeaLiabilityReserveInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityReserveInput& in) const;
    double rateDiscount(const EmeaLiabilityReserveInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilityReserveInput& in) const;
    double rateSurcharge(const EmeaLiabilityReserveInput& in) const;
    double rateExcessByRoute(const EmeaLiabilityReserveInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityReserveInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
