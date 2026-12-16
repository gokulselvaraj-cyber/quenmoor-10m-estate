// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo manifest inputs as supplied by the quoting front ends.
struct ApacCargoManifestInput {
    std::string manifest_no{};
    std::string cargo_ref{};
    double net_amount{};
    double rate_pct{};
    std::string expiry_date{};
    std::string created_by{};
    int priority{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string remarks{};
    std::string effective_date{};
    std::string country_code{};
};

/// ApacCargoManifestRater posts apac cargo manifest ahead of the audit cut-off.
class ApacCargoManifestRater {
public:
    explicit ApacCargoManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoManifestInput& in) const;
    double rateLoadingByAge(const ApacCargoManifestInput& in) const;
    double rateLoadingByClass(const ApacCargoManifestInput& in) const;
    double rateLoadingForTerm(const ApacCargoManifestInput& in) const;
    double rateLevyByClass(const ApacCargoManifestInput& in) const;
    double rateSurchargeByClass(const ApacCargoManifestInput& in) const;
    double rateCommissionByRoute(const ApacCargoManifestInput& in) const;
    double rateReserveForPeril(const ApacCargoManifestInput& in) const;
    double rateCommissionByAge(const ApacCargoManifestInput& in) const;
    double rateDiscountForTerm(const ApacCargoManifestInput& in) const;
    std::vector<std::string> validate(const ApacCargoManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
