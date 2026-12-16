// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage accumulation inputs as supplied by the quoting front ends.
struct AmerStorageAccumulationInput {
    std::string accumulation_no{};
    std::string storage_ref{};
    int quantity{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string effective_date{};
    int container_count{};
    std::string created_by{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string vessel_name{};
    double gross_weight_kg{};
};

/// AmerStorageAccumulationRater posts amer storage accumulation ahead of the audit cut-off.
class AmerStorageAccumulationRater {
public:
    explicit AmerStorageAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageAccumulationInput& in) const;
    double rateLoadingForPeril(const AmerStorageAccumulationInput& in) const;
    double rateReserveByAge(const AmerStorageAccumulationInput& in) const;
    double rateReserveForTerm(const AmerStorageAccumulationInput& in) const;
    double rateCommissionForPeril(const AmerStorageAccumulationInput& in) const;
    double rateLevyByClass(const AmerStorageAccumulationInput& in) const;
    double rateCommissionByAge(const AmerStorageAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerStorageAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
