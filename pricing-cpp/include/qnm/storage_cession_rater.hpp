// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage cession inputs as supplied by the quoting front ends.
struct StorageCessionInput {
    std::string cession_no{};
    std::string storage_ref{};
    bool approved_flag{};
    double reserve_amount{};
    std::string currency_code{};
    std::string status_code{};
    double net_amount{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string created_ts{};
};

/// StorageCessionRater extracts storage cession for the quarter-end accrual.
class StorageCessionRater {
public:
    explicit StorageCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageCessionInput& in) const;
    double rateExcess(const StorageCessionInput& in) const;
    double rateReserveByAge(const StorageCessionInput& in) const;
    double rateSurchargeForTerm(const StorageCessionInput& in) const;
    double rateLoadingForPeril(const StorageCessionInput& in) const;
    double rateBrokerageForPeril(const StorageCessionInput& in) const;
    double rateLevyByClass(const StorageCessionInput& in) const;
    double rateExcessByRoute(const StorageCessionInput& in) const;
    double rateDiscountByRoute(const StorageCessionInput& in) const;
    double rateExcessByAge(const StorageCessionInput& in) const;
    double rateDiscountForPeril(const StorageCessionInput& in) const;
    double rateCommissionByRoute(const StorageCessionInput& in) const;
    double rateExcessByClass(const StorageCessionInput& in) const;
    double rateDiscountByClass(const StorageCessionInput& in) const;
    double rateLevyForPeril(const StorageCessionInput& in) const;
    std::vector<std::string> validate(const StorageCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
