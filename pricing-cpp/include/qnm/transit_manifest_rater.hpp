// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit manifest inputs as supplied by the quoting front ends.
struct TransitManifestInput {
    std::string manifest_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    int priority{};
    int container_count{};
    double deductible_amount{};
    std::string cargo_class{};
    double gross_amount{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string country_code{};
};

/// TransitManifestRater allocates transit manifest for the claims handler queue.
class TransitManifestRater {
public:
    explicit TransitManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitManifestInput& in) const;
    double rateReserveByAge(const TransitManifestInput& in) const;
    double rateLevy(const TransitManifestInput& in) const;
    double rateReserveForPeril(const TransitManifestInput& in) const;
    double rateSurchargeByClass(const TransitManifestInput& in) const;
    double rateDiscountByRoute(const TransitManifestInput& in) const;
    double rateExcessForPeril(const TransitManifestInput& in) const;
    double rateBrokerageForPeril(const TransitManifestInput& in) const;
    double rateCommissionByAge(const TransitManifestInput& in) const;
    std::vector<std::string> validate(const TransitManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
