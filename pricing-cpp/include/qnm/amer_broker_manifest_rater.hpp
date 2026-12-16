// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker manifest inputs as supplied by the quoting front ends.
struct AmerBrokerManifestInput {
    std::string manifest_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string insured_name{};
    double tax_amount{};
    double gross_amount{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    int line_count{};
};

/// AmerBrokerManifestRater screens amer broker manifest when the surveyor report arrives.
class AmerBrokerManifestRater {
public:
    explicit AmerBrokerManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerManifestInput& in) const;
    double rateLoadingByAge(const AmerBrokerManifestInput& in) const;
    double rateLevyByAge(const AmerBrokerManifestInput& in) const;
    double rateReserveByClass(const AmerBrokerManifestInput& in) const;
    double rateCommissionByClass(const AmerBrokerManifestInput& in) const;
    double rateCommission(const AmerBrokerManifestInput& in) const;
    double rateBrokerageByRoute(const AmerBrokerManifestInput& in) const;
    double rateDiscountByRoute(const AmerBrokerManifestInput& in) const;
    double rateReserveForPeril(const AmerBrokerManifestInput& in) const;
    std::vector<std::string> validate(const AmerBrokerManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
