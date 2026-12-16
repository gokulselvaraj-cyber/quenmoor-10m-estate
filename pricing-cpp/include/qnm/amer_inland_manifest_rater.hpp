// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland manifest inputs as supplied by the quoting front ends.
struct AmerInlandManifestInput {
    std::string manifest_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string country_code{};
    int priority{};
    double deductible_amount{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string effective_date{};
};

/// AmerInlandManifestRater enriches amer inland manifest for the monthly bordereau.
class AmerInlandManifestRater {
public:
    explicit AmerInlandManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandManifestInput& in) const;
    double rateExcessByAge(const AmerInlandManifestInput& in) const;
    double rateReserveForPeril(const AmerInlandManifestInput& in) const;
    double rateExcess(const AmerInlandManifestInput& in) const;
    double rateDiscountByRoute(const AmerInlandManifestInput& in) const;
    double rateBrokerageForTerm(const AmerInlandManifestInput& in) const;
    double rateCommissionByAge(const AmerInlandManifestInput& in) const;
    double rateLoadingForPeril(const AmerInlandManifestInput& in) const;
    std::vector<std::string> validate(const AmerInlandManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
