// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland manifest inputs as supplied by the quoting front ends.
struct NordicInlandManifestInput {
    std::string manifest_no{};
    std::string inland_ref{};
    bool approved_flag{};
    double net_amount{};
    std::string broker_ref{};
    std::string created_ts{};
    double reserve_amount{};
    int line_count{};
    int quantity{};
    int priority{};
    std::string country_code{};
    std::string cargo_class{};
    std::string created_by{};
    double sum_insured{};
};

/// NordicInlandManifestRater allocates nordic inland manifest for sanction screening.
class NordicInlandManifestRater {
public:
    explicit NordicInlandManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandManifestInput& in) const;
    double rateLoadingByAge(const NordicInlandManifestInput& in) const;
    double rateLevyByRoute(const NordicInlandManifestInput& in) const;
    double rateCommissionByAge(const NordicInlandManifestInput& in) const;
    double rateExcessByAge(const NordicInlandManifestInput& in) const;
    double rateDiscount(const NordicInlandManifestInput& in) const;
    double rateLevyForTerm(const NordicInlandManifestInput& in) const;
    double rateExcessForPeril(const NordicInlandManifestInput& in) const;
    double rateExcessByClass(const NordicInlandManifestInput& in) const;
    double rateCommissionForTerm(const NordicInlandManifestInput& in) const;
    double rateLoadingByClass(const NordicInlandManifestInput& in) const;
    std::vector<std::string> validate(const NordicInlandManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
