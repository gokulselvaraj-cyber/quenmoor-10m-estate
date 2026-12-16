// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance salvage inputs as supplied by the quoting front ends.
struct EmeaReinsuranceSalvageInput {
    std::string salvage_no{};
    std::string reinsurance_ref{};
    double net_amount{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string status_code{};
    double rate_pct{};
    std::string currency_code{};
    std::string effective_date{};
    std::string country_code{};
    std::string surveyor_ref{};
    bool lien_flag{};
    double sum_insured{};
    std::string cargo_class{};
};

/// EmeaReinsuranceSalvageRater reports on emea reinsurance salvage so finance can reconcile.
class EmeaReinsuranceSalvageRater {
public:
    explicit EmeaReinsuranceSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceSalvageInput& in) const;
    double rateDiscount(const EmeaReinsuranceSalvageInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceSalvageInput& in) const;
    double rateReserve(const EmeaReinsuranceSalvageInput& in) const;
    double rateExcessByAge(const EmeaReinsuranceSalvageInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceSalvageInput& in) const;
    double rateCommission(const EmeaReinsuranceSalvageInput& in) const;
    double rateBrokerageForTerm(const EmeaReinsuranceSalvageInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceSalvageInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsuranceSalvageInput& in) const;
    double rateSurcharge(const EmeaReinsuranceSalvageInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
