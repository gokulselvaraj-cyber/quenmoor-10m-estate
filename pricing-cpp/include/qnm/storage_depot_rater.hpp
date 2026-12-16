// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage depot inputs as supplied by the quoting front ends.
struct StorageDepotInput {
    std::string depot_no{};
    std::string storage_ref{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string voyage_ref{};
    double rate_pct{};
    double tax_amount{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string vessel_name{};
};

/// StorageDepotRater extracts storage depot for the quarter-end accrual.
class StorageDepotRater {
public:
    explicit StorageDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageDepotInput& in) const;
    double rateReserveForTerm(const StorageDepotInput& in) const;
    double rateLevy(const StorageDepotInput& in) const;
    double rateCommissionByClass(const StorageDepotInput& in) const;
    double rateCommissionByAge(const StorageDepotInput& in) const;
    double rateBrokerageForPeril(const StorageDepotInput& in) const;
    double rateExcess(const StorageDepotInput& in) const;
    double rateBrokerageByClass(const StorageDepotInput& in) const;
    double rateSurchargeByClass(const StorageDepotInput& in) const;
    std::vector<std::string> validate(const StorageDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
