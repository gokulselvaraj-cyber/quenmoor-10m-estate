// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage salvage inputs as supplied by the quoting front ends.
struct ApacStorageSalvageInput {
    std::string salvage_no{};
    std::string storage_ref{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string status_code{};
    std::string surveyor_ref{};
    double deductible_amount{};
    int container_count{};
    double gross_weight_kg{};
};

/// ApacStorageSalvageRater flags apac storage salvage when the surveyor report arrives.
class ApacStorageSalvageRater {
public:
    explicit ApacStorageSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageSalvageInput& in) const;
    double rateExcess(const ApacStorageSalvageInput& in) const;
    double rateLoadingForPeril(const ApacStorageSalvageInput& in) const;
    double rateSurchargeForTerm(const ApacStorageSalvageInput& in) const;
    double rateCommission(const ApacStorageSalvageInput& in) const;
    double rateReserveByClass(const ApacStorageSalvageInput& in) const;
    std::vector<std::string> validate(const ApacStorageSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
