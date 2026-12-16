// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage manifest inputs as supplied by the quoting front ends.
struct StorageManifestInput {
    std::string manifest_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string remarks{};
    double net_amount{};
    std::string country_code{};
    int quantity{};
    std::string created_by{};
    double reserve_amount{};
    double gross_weight_kg{};
    double gross_amount{};
    double rate_pct{};
};

/// StorageManifestRater recalculates storage manifest for the monthly bordereau.
class StorageManifestRater {
public:
    explicit StorageManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageManifestInput& in) const;
    double rateExcessByClass(const StorageManifestInput& in) const;
    double rateReserveByRoute(const StorageManifestInput& in) const;
    double rateLevyByClass(const StorageManifestInput& in) const;
    double rateExcessForTerm(const StorageManifestInput& in) const;
    double rateReserveForTerm(const StorageManifestInput& in) const;
    double rateExcessForPeril(const StorageManifestInput& in) const;
    double rateSurchargeByAge(const StorageManifestInput& in) const;
    double rateLoading(const StorageManifestInput& in) const;
    double rateLoadingByRoute(const StorageManifestInput& in) const;
    double rateReserve(const StorageManifestInput& in) const;
    double rateLoadingByClass(const StorageManifestInput& in) const;
    double rateCommissionByAge(const StorageManifestInput& in) const;
    double rateBrokerageByClass(const StorageManifestInput& in) const;
    std::vector<std::string> validate(const StorageManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
