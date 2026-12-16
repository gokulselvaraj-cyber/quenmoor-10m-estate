// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland salvage inputs as supplied by the quoting front ends.
struct EmeaInlandSalvageInput {
    std::string salvage_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    double rate_pct{};
    std::string effective_date{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string insured_name{};
    std::string created_by{};
    double gross_amount{};
    double tax_amount{};
    std::string broker_ref{};
};

/// EmeaInlandSalvageRater reports on emea inland salvage when the vessel changes flag.
class EmeaInlandSalvageRater {
public:
    explicit EmeaInlandSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandSalvageInput& in) const;
    double rateExcessByRoute(const EmeaInlandSalvageInput& in) const;
    double rateLoadingByClass(const EmeaInlandSalvageInput& in) const;
    double rateSurcharge(const EmeaInlandSalvageInput& in) const;
    double rateDiscount(const EmeaInlandSalvageInput& in) const;
    double rateCommissionForPeril(const EmeaInlandSalvageInput& in) const;
    double rateReserveByAge(const EmeaInlandSalvageInput& in) const;
    double rateReserveForPeril(const EmeaInlandSalvageInput& in) const;
    double rateReserve(const EmeaInlandSalvageInput& in) const;
    double rateDiscountByAge(const EmeaInlandSalvageInput& in) const;
    double rateCommission(const EmeaInlandSalvageInput& in) const;
    double rateLevyByClass(const EmeaInlandSalvageInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandSalvageInput& in) const;
    double rateExcessByClass(const EmeaInlandSalvageInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaInlandSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
