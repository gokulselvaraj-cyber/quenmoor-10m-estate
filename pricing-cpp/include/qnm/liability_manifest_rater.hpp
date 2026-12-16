// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability manifest inputs as supplied by the quoting front ends.
struct LiabilityManifestInput {
    std::string manifest_no{};
    std::string liability_ref{};
    std::string port_of_loading{};
    int priority{};
    std::string country_code{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string peril_code{};
    double deductible_amount{};
};

/// LiabilityManifestRater reconciles liability manifest for the claims handler queue.
class LiabilityManifestRater {
public:
    explicit LiabilityManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityManifestInput& in) const;
    double rateLoading(const LiabilityManifestInput& in) const;
    double rateSurcharge(const LiabilityManifestInput& in) const;
    double rateDiscount(const LiabilityManifestInput& in) const;
    double rateDiscountByAge(const LiabilityManifestInput& in) const;
    std::vector<std::string> validate(const LiabilityManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
