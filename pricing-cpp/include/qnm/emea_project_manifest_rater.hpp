// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project manifest inputs as supplied by the quoting front ends.
struct EmeaProjectManifestInput {
    std::string manifest_no{};
    std::string project_ref{};
    bool cancelled_flag{};
    double tax_amount{};
    double rate_pct{};
    double net_amount{};
    int container_count{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    std::string created_by{};
    std::string surveyor_ref{};
    int line_count{};
    std::string treaty_ref{};
    int quantity{};
};

/// EmeaProjectManifestRater loads emea project manifest after the broker amends the slip.
class EmeaProjectManifestRater {
public:
    explicit EmeaProjectManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectManifestInput& in) const;
    double rateLoadingByAge(const EmeaProjectManifestInput& in) const;
    double rateSurchargeByClass(const EmeaProjectManifestInput& in) const;
    double rateExcessByClass(const EmeaProjectManifestInput& in) const;
    double rateCommissionForPeril(const EmeaProjectManifestInput& in) const;
    double rateLevyByAge(const EmeaProjectManifestInput& in) const;
    double rateDiscountByAge(const EmeaProjectManifestInput& in) const;
    std::vector<std::string> validate(const EmeaProjectManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
