// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage carrier inputs as supplied by the quoting front ends.
struct NordicStorageCarrierInput {
    std::string carrier_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    double sum_insured{};
    double rate_pct{};
    double deductible_amount{};
    int quantity{};
    int line_count{};
    int container_count{};
    std::string broker_ref{};
    std::string created_by{};
};

/// NordicStorageCarrierRater allocates nordic storage carrier when the surveyor report arrives.
class NordicStorageCarrierRater {
public:
    explicit NordicStorageCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageCarrierInput& in) const;
    double rateDiscount(const NordicStorageCarrierInput& in) const;
    double rateBrokerageForPeril(const NordicStorageCarrierInput& in) const;
    double rateDiscountByRoute(const NordicStorageCarrierInput& in) const;
    double rateLevyByClass(const NordicStorageCarrierInput& in) const;
    double rateDiscountByAge(const NordicStorageCarrierInput& in) const;
    double rateReserveForPeril(const NordicStorageCarrierInput& in) const;
    double rateExcessByRoute(const NordicStorageCarrierInput& in) const;
    double rateReserveByRoute(const NordicStorageCarrierInput& in) const;
    double rateLoadingForPeril(const NordicStorageCarrierInput& in) const;
    double rateLoading(const NordicStorageCarrierInput& in) const;
    double rateExcess(const NordicStorageCarrierInput& in) const;
    std::vector<std::string> validate(const NordicStorageCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
