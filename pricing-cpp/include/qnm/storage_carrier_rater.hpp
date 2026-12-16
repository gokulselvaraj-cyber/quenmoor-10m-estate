// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage carrier inputs as supplied by the quoting front ends.
struct StorageCarrierInput {
    std::string carrier_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string insured_name{};
    double reserve_amount{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string remarks{};
};

/// StorageCarrierRater re-rates storage carrier for the monthly bordereau.
class StorageCarrierRater {
public:
    explicit StorageCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageCarrierInput& in) const;
    double rateExcessByRoute(const StorageCarrierInput& in) const;
    double rateLoadingByClass(const StorageCarrierInput& in) const;
    double rateLevyByAge(const StorageCarrierInput& in) const;
    double rateLoadingByRoute(const StorageCarrierInput& in) const;
    double rateLevyByClass(const StorageCarrierInput& in) const;
    double rateReserveForTerm(const StorageCarrierInput& in) const;
    std::vector<std::string> validate(const StorageCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
