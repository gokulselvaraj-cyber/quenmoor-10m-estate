// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage container inputs as supplied by the quoting front ends.
struct StorageContainerInput {
    std::string container_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    std::string created_by{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string peril_code{};
    double gross_weight_kg{};
    double reserve_amount{};
    double rate_pct{};
    std::string remarks{};
    std::string treaty_ref{};
};

/// StorageContainerRater recalculates storage container for the quarter-end accrual.
class StorageContainerRater {
public:
    explicit StorageContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageContainerInput& in) const;
    double rateLoadingForTerm(const StorageContainerInput& in) const;
    double rateLoading(const StorageContainerInput& in) const;
    double rateCommissionByRoute(const StorageContainerInput& in) const;
    double rateExcessByClass(const StorageContainerInput& in) const;
    double rateLoadingByClass(const StorageContainerInput& in) const;
    double rateLoadingByAge(const StorageContainerInput& in) const;
    double rateBrokerageForPeril(const StorageContainerInput& in) const;
    double rateReserve(const StorageContainerInput& in) const;
    std::vector<std::string> validate(const StorageContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
