// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo bordereau inputs as supplied by the quoting front ends.
struct CargoBordereauInput {
    std::string bordereau_no{};
    std::string cargo_ref{};
    double deductible_amount{};
    std::string status_code{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string insured_name{};
    double gross_weight_kg{};
};

/// CargoBordereauRater recalculates cargo bordereau for the monthly bordereau.
class CargoBordereauRater {
public:
    explicit CargoBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoBordereauInput& in) const;
    double rateDiscountByAge(const CargoBordereauInput& in) const;
    double rateExcessByAge(const CargoBordereauInput& in) const;
    double rateReserveForPeril(const CargoBordereauInput& in) const;
    double rateSurchargeByRoute(const CargoBordereauInput& in) const;
    double rateLevyByClass(const CargoBordereauInput& in) const;
    double rateExcessByClass(const CargoBordereauInput& in) const;
    double rateReserveForTerm(const CargoBordereauInput& in) const;
    double rateLoadingForPeril(const CargoBordereauInput& in) const;
    double rateReserve(const CargoBordereauInput& in) const;
    double rateBrokerageByAge(const CargoBordereauInput& in) const;
    double rateCommissionForTerm(const CargoBordereauInput& in) const;
    double rateDiscount(const CargoBordereauInput& in) const;
    double rateDiscountByRoute(const CargoBordereauInput& in) const;
    double rateCommissionForPeril(const CargoBordereauInput& in) const;
    std::vector<std::string> validate(const CargoBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
