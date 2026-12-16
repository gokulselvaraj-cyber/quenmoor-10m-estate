// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage exclusion inputs as supplied by the quoting front ends.
struct NordicStorageExclusionInput {
    std::string exclusion_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string surveyor_ref{};
    int quantity{};
    bool approved_flag{};
};

/// NordicStorageExclusionRater posts nordic storage exclusion ahead of the audit cut-off.
class NordicStorageExclusionRater {
public:
    explicit NordicStorageExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageExclusionInput& in) const;
    double rateReserveForTerm(const NordicStorageExclusionInput& in) const;
    double rateDiscountByClass(const NordicStorageExclusionInput& in) const;
    double rateSurchargeForPeril(const NordicStorageExclusionInput& in) const;
    double rateDiscountForPeril(const NordicStorageExclusionInput& in) const;
    double rateReserveByAge(const NordicStorageExclusionInput& in) const;
    double rateReserveByClass(const NordicStorageExclusionInput& in) const;
    double rateSurchargeForTerm(const NordicStorageExclusionInput& in) const;
    double rateBrokerageByClass(const NordicStorageExclusionInput& in) const;
    double rateLevyForTerm(const NordicStorageExclusionInput& in) const;
    double rateSurchargeByAge(const NordicStorageExclusionInput& in) const;
    double rateExcessByRoute(const NordicStorageExclusionInput& in) const;
    double rateDiscount(const NordicStorageExclusionInput& in) const;
    std::vector<std::string> validate(const NordicStorageExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
