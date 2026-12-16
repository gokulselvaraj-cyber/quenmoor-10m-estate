// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo slip inputs as supplied by the quoting front ends.
struct CargoSlipInput {
    std::string slip_no{};
    std::string cargo_ref{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string contact_email{};
    double deductible_amount{};
    std::string peril_code{};
    double sum_insured{};
    bool lien_flag{};
    double tax_amount{};
    std::string expiry_date{};
};

/// CargoSlipRater recalculates cargo slip so finance can reconcile.
class CargoSlipRater {
public:
    explicit CargoSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoSlipInput& in) const;
    double rateExcessForPeril(const CargoSlipInput& in) const;
    double rateExcessForTerm(const CargoSlipInput& in) const;
    double rateCommissionByClass(const CargoSlipInput& in) const;
    double rateBrokerageForTerm(const CargoSlipInput& in) const;
    double rateLevyForPeril(const CargoSlipInput& in) const;
    double rateSurchargeForPeril(const CargoSlipInput& in) const;
    double rateLevyForTerm(const CargoSlipInput& in) const;
    double rateCommissionForTerm(const CargoSlipInput& in) const;
    double rateLevyByRoute(const CargoSlipInput& in) const;
    double rateLoadingByRoute(const CargoSlipInput& in) const;
    double rateCommission(const CargoSlipInput& in) const;
    double rateSurcharge(const CargoSlipInput& in) const;
    double rateCommissionForPeril(const CargoSlipInput& in) const;
    std::vector<std::string> validate(const CargoSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
