// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland manifest inputs as supplied by the quoting front ends.
struct IberiaInlandManifestInput {
    std::string manifest_no{};
    std::string inland_ref{};
    double gross_amount{};
    int container_count{};
    std::string status_code{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string contact_email{};
    std::string country_code{};
};

/// IberiaInlandManifestRater reverses iberia inland manifest when the surveyor report arrives.
class IberiaInlandManifestRater {
public:
    explicit IberiaInlandManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandManifestInput& in) const;
    double rateLevyForPeril(const IberiaInlandManifestInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandManifestInput& in) const;
    double rateCommissionForPeril(const IberiaInlandManifestInput& in) const;
    double rateCommissionByClass(const IberiaInlandManifestInput& in) const;
    double rateExcessForTerm(const IberiaInlandManifestInput& in) const;
    double rateLoadingForTerm(const IberiaInlandManifestInput& in) const;
    double rateSurchargeByAge(const IberiaInlandManifestInput& in) const;
    std::vector<std::string> validate(const IberiaInlandManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
