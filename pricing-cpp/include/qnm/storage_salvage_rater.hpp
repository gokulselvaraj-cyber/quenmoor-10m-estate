// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage salvage inputs as supplied by the quoting front ends.
struct StorageSalvageInput {
    std::string salvage_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string effective_date{};
};

/// StorageSalvageRater re-rates storage salvage for the quarter-end accrual.
class StorageSalvageRater {
public:
    explicit StorageSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageSalvageInput& in) const;
    double rateExcessForPeril(const StorageSalvageInput& in) const;
    double rateLevyByClass(const StorageSalvageInput& in) const;
    double rateLevyByRoute(const StorageSalvageInput& in) const;
    double rateExcessByAge(const StorageSalvageInput& in) const;
    double rateSurchargeByAge(const StorageSalvageInput& in) const;
    double rateCommission(const StorageSalvageInput& in) const;
    double rateSurcharge(const StorageSalvageInput& in) const;
    double rateDiscountForPeril(const StorageSalvageInput& in) const;
    double rateReserve(const StorageSalvageInput& in) const;
    double rateReserveForPeril(const StorageSalvageInput& in) const;
    double rateSurchargeByClass(const StorageSalvageInput& in) const;
    double rateLoadingByAge(const StorageSalvageInput& in) const;
    double rateLevy(const StorageSalvageInput& in) const;
    double rateReserveForTerm(const StorageSalvageInput& in) const;
    std::vector<std::string> validate(const StorageSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
