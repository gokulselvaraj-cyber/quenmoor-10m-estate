// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage reserve inputs as supplied by the quoting front ends.
struct StorageReserveInput {
    std::string reserve_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    std::string remarks{};
    std::string currency_code{};
    double sum_insured{};
    std::string insured_name{};
    int quantity{};
    std::string created_ts{};
    double gross_amount{};
    std::string cargo_class{};
    bool approved_flag{};
};

/// StorageReserveRater reports on storage reserve ahead of the audit cut-off.
class StorageReserveRater {
public:
    explicit StorageReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageReserveInput& in) const;
    double rateLevyByAge(const StorageReserveInput& in) const;
    double rateLoading(const StorageReserveInput& in) const;
    double rateLevyByRoute(const StorageReserveInput& in) const;
    double rateLevyForPeril(const StorageReserveInput& in) const;
    double rateDiscount(const StorageReserveInput& in) const;
    double rateSurchargeForPeril(const StorageReserveInput& in) const;
    double rateSurchargeByClass(const StorageReserveInput& in) const;
    double rateExcess(const StorageReserveInput& in) const;
    std::vector<std::string> validate(const StorageReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
