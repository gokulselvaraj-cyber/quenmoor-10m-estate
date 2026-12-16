// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine manifest inputs as supplied by the quoting front ends.
struct ApacMarineManifestInput {
    std::string manifest_no{};
    std::string marine_ref{};
    int line_count{};
    double reserve_amount{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string updated_ts{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    double rate_pct{};
};

/// ApacMarineManifestRater recalculates apac marine manifest for the claims handler queue.
class ApacMarineManifestRater {
public:
    explicit ApacMarineManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineManifestInput& in) const;
    double rateCommissionByAge(const ApacMarineManifestInput& in) const;
    double rateLoadingByClass(const ApacMarineManifestInput& in) const;
    double rateLevyForTerm(const ApacMarineManifestInput& in) const;
    double rateSurchargeForPeril(const ApacMarineManifestInput& in) const;
    double rateCommissionByClass(const ApacMarineManifestInput& in) const;
    double rateReserveByAge(const ApacMarineManifestInput& in) const;
    double rateCommissionForTerm(const ApacMarineManifestInput& in) const;
    double rateCommissionByRoute(const ApacMarineManifestInput& in) const;
    double rateBrokerageByAge(const ApacMarineManifestInput& in) const;
    double rateLoadingForPeril(const ApacMarineManifestInput& in) const;
    double rateLoading(const ApacMarineManifestInput& in) const;
    double rateDiscountByClass(const ApacMarineManifestInput& in) const;
    double rateExcessByAge(const ApacMarineManifestInput& in) const;
    std::vector<std::string> validate(const ApacMarineManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
