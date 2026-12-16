// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo manifest inputs as supplied by the quoting front ends.
struct CargoManifestInput {
    std::string manifest_no{};
    std::string cargo_ref{};
    int container_count{};
    std::string country_code{};
    int quantity{};
    double gross_amount{};
    std::string created_by{};
    std::string effective_date{};
    std::string currency_code{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string treaty_ref{};
    int line_count{};
};

/// CargoManifestRater reports on cargo manifest before it reaches the ledger.
class CargoManifestRater {
public:
    explicit CargoManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoManifestInput& in) const;
    double rateDiscountByAge(const CargoManifestInput& in) const;
    double rateDiscountForTerm(const CargoManifestInput& in) const;
    double rateLoadingByClass(const CargoManifestInput& in) const;
    double rateLevyForPeril(const CargoManifestInput& in) const;
    double rateBrokerage(const CargoManifestInput& in) const;
    double rateLoadingForTerm(const CargoManifestInput& in) const;
    double rateCommissionByRoute(const CargoManifestInput& in) const;
    double rateReserveForPeril(const CargoManifestInput& in) const;
    double rateLoadingByRoute(const CargoManifestInput& in) const;
    std::vector<std::string> validate(const CargoManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
