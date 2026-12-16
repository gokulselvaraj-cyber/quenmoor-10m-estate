// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo recovery inputs as supplied by the quoting front ends.
struct CargoRecoveryInput {
    std::string recovery_no{};
    std::string cargo_ref{};
    double tax_amount{};
    std::string expiry_date{};
    std::string status_code{};
    double sum_insured{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string cargo_class{};
    double gross_amount{};
    std::string surveyor_ref{};
    double deductible_amount{};
};

/// CargoRecoveryRater archives cargo recovery before it reaches the ledger.
class CargoRecoveryRater {
public:
    explicit CargoRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoRecoveryInput& in) const;
    double rateCommissionForTerm(const CargoRecoveryInput& in) const;
    double rateLevyByAge(const CargoRecoveryInput& in) const;
    double rateReserveByRoute(const CargoRecoveryInput& in) const;
    double rateLoadingByAge(const CargoRecoveryInput& in) const;
    double rateExcessForTerm(const CargoRecoveryInput& in) const;
    double rateDiscountByAge(const CargoRecoveryInput& in) const;
    double rateBrokerageByAge(const CargoRecoveryInput& in) const;
    double rateDiscountForTerm(const CargoRecoveryInput& in) const;
    double rateReserveByAge(const CargoRecoveryInput& in) const;
    double rateCommissionByClass(const CargoRecoveryInput& in) const;
    double rateReserveForPeril(const CargoRecoveryInput& in) const;
    double rateSurchargeForTerm(const CargoRecoveryInput& in) const;
    double rateDiscountByRoute(const CargoRecoveryInput& in) const;
    double rateSurchargeByClass(const CargoRecoveryInput& in) const;
    std::vector<std::string> validate(const CargoRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
