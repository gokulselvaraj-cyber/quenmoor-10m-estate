// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project manifest inputs as supplied by the quoting front ends.
struct AmerProjectManifestInput {
    std::string manifest_no{};
    std::string project_ref{};
    std::string currency_code{};
    bool lien_flag{};
    int container_count{};
    std::string voyage_ref{};
    double net_amount{};
    std::string contact_email{};
    std::string created_by{};
    int quantity{};
    double deductible_amount{};
    std::string effective_date{};
};

/// AmerProjectManifestRater allocates amer project manifest after the broker amends the slip.
class AmerProjectManifestRater {
public:
    explicit AmerProjectManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectManifestInput& in) const;
    double rateCommissionByClass(const AmerProjectManifestInput& in) const;
    double rateCommissionByAge(const AmerProjectManifestInput& in) const;
    double rateLevyForPeril(const AmerProjectManifestInput& in) const;
    double rateDiscountByAge(const AmerProjectManifestInput& in) const;
    double rateLevy(const AmerProjectManifestInput& in) const;
    double rateBrokerageForTerm(const AmerProjectManifestInput& in) const;
    double rateReserveByRoute(const AmerProjectManifestInput& in) const;
    double rateBrokerageByClass(const AmerProjectManifestInput& in) const;
    double rateLevyForTerm(const AmerProjectManifestInput& in) const;
    double rateLevyByAge(const AmerProjectManifestInput& in) const;
    double rateDiscountByClass(const AmerProjectManifestInput& in) const;
    double rateReserveByAge(const AmerProjectManifestInput& in) const;
    std::vector<std::string> validate(const AmerProjectManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
