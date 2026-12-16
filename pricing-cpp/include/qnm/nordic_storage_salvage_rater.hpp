// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage salvage inputs as supplied by the quoting front ends.
struct NordicStorageSalvageInput {
    std::string salvage_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    bool approved_flag{};
    double deductible_amount{};
    std::string created_by{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    double net_amount{};
};

/// NordicStorageSalvageRater allocates nordic storage salvage so finance can reconcile.
class NordicStorageSalvageRater {
public:
    explicit NordicStorageSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageSalvageInput& in) const;
    double rateLoadingForPeril(const NordicStorageSalvageInput& in) const;
    double rateReserveForPeril(const NordicStorageSalvageInput& in) const;
    double rateCommissionByAge(const NordicStorageSalvageInput& in) const;
    double rateReserveByAge(const NordicStorageSalvageInput& in) const;
    double rateDiscount(const NordicStorageSalvageInput& in) const;
    double rateExcessForPeril(const NordicStorageSalvageInput& in) const;
    double rateLoadingByClass(const NordicStorageSalvageInput& in) const;
    double rateSurchargeByAge(const NordicStorageSalvageInput& in) const;
    double rateDiscountForTerm(const NordicStorageSalvageInput& in) const;
    double rateLoadingByAge(const NordicStorageSalvageInput& in) const;
    double rateLoadingForTerm(const NordicStorageSalvageInput& in) const;
    double rateBrokerageByAge(const NordicStorageSalvageInput& in) const;
    double rateSurchargeByRoute(const NordicStorageSalvageInput& in) const;
    std::vector<std::string> validate(const NordicStorageSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
