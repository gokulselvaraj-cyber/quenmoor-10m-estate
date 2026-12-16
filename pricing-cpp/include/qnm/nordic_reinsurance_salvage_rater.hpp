// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance salvage inputs as supplied by the quoting front ends.
struct NordicReinsuranceSalvageInput {
    std::string salvage_no{};
    std::string reinsurance_ref{};
    int quantity{};
    std::string effective_date{};
    int container_count{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string created_by{};
    std::string peril_code{};
    std::string cargo_class{};
    double net_amount{};
};

/// NordicReinsuranceSalvageRater flags nordic reinsurance salvage so finance can reconcile.
class NordicReinsuranceSalvageRater {
public:
    explicit NordicReinsuranceSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceSalvageInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceSalvageInput& in) const;
    double rateDiscountForTerm(const NordicReinsuranceSalvageInput& in) const;
    double rateSurchargeByClass(const NordicReinsuranceSalvageInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceSalvageInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceSalvageInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceSalvageInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceSalvageInput& in) const;
    double rateExcessByRoute(const NordicReinsuranceSalvageInput& in) const;
    double rateSurchargeForTerm(const NordicReinsuranceSalvageInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceSalvageInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceSalvageInput& in) const;
    double rateExcessByClass(const NordicReinsuranceSalvageInput& in) const;
    double rateDiscount(const NordicReinsuranceSalvageInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceSalvageInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
