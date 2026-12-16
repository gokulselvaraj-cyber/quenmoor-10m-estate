// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance manifest inputs as supplied by the quoting front ends.
struct AmerReinsuranceManifestInput {
    std::string manifest_no{};
    std::string reinsurance_ref{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string created_by{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string country_code{};
    double sum_insured{};
    bool cancelled_flag{};
    double reserve_amount{};
};

/// AmerReinsuranceManifestRater allocates amer reinsurance manifest when the vessel changes flag.
class AmerReinsuranceManifestRater {
public:
    explicit AmerReinsuranceManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceManifestInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceManifestInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceManifestInput& in) const;
    double rateLevyByAge(const AmerReinsuranceManifestInput& in) const;
    double rateExcessByClass(const AmerReinsuranceManifestInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
