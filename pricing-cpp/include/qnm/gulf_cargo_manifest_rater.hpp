// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo manifest inputs as supplied by the quoting front ends.
struct GulfCargoManifestInput {
    std::string manifest_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    std::string status_code{};
    double gross_weight_kg{};
    int quantity{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string expiry_date{};
    std::string country_code{};
    std::string created_by{};
    double deductible_amount{};
    std::string insured_name{};
};

/// GulfCargoManifestRater validates gulf cargo manifest for the claims handler queue.
class GulfCargoManifestRater {
public:
    explicit GulfCargoManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoManifestInput& in) const;
    double rateBrokerageForPeril(const GulfCargoManifestInput& in) const;
    double rateExcessByAge(const GulfCargoManifestInput& in) const;
    double rateLoadingForTerm(const GulfCargoManifestInput& in) const;
    double rateReserveForTerm(const GulfCargoManifestInput& in) const;
    double rateDiscountByRoute(const GulfCargoManifestInput& in) const;
    double rateLoadingByAge(const GulfCargoManifestInput& in) const;
    double rateSurchargeByAge(const GulfCargoManifestInput& in) const;
    double rateLevyByAge(const GulfCargoManifestInput& in) const;
    double rateSurcharge(const GulfCargoManifestInput& in) const;
    double rateLoadingByClass(const GulfCargoManifestInput& in) const;
    std::vector<std::string> validate(const GulfCargoManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
