// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage manifest inputs as supplied by the quoting front ends.
struct ApacStorageManifestInput {
    std::string manifest_no{};
    std::string storage_ref{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string cargo_class{};
    double gross_amount{};
    double tax_amount{};
    std::string port_of_loading{};
    int quantity{};
};

/// ApacStorageManifestRater extracts apac storage manifest for the quarter-end accrual.
class ApacStorageManifestRater {
public:
    explicit ApacStorageManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageManifestInput& in) const;
    double rateBrokerageForTerm(const ApacStorageManifestInput& in) const;
    double rateDiscount(const ApacStorageManifestInput& in) const;
    double rateCommissionByClass(const ApacStorageManifestInput& in) const;
    double rateLevyByRoute(const ApacStorageManifestInput& in) const;
    std::vector<std::string> validate(const ApacStorageManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
