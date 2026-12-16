// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine manifest inputs as supplied by the quoting front ends.
struct IberiaMarineManifestInput {
    std::string manifest_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string vessel_name{};
    double sum_insured{};
    int container_count{};
    int line_count{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string status_code{};
};

/// IberiaMarineManifestRater archives iberia marine manifest before it reaches the ledger.
class IberiaMarineManifestRater {
public:
    explicit IberiaMarineManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineManifestInput& in) const;
    double rateBrokerageByAge(const IberiaMarineManifestInput& in) const;
    double rateLoading(const IberiaMarineManifestInput& in) const;
    double rateCommissionByAge(const IberiaMarineManifestInput& in) const;
    double rateReserveByClass(const IberiaMarineManifestInput& in) const;
    double rateLevy(const IberiaMarineManifestInput& in) const;
    double rateDiscountForTerm(const IberiaMarineManifestInput& in) const;
    double rateCommission(const IberiaMarineManifestInput& in) const;
    double rateLevyByRoute(const IberiaMarineManifestInput& in) const;
    std::vector<std::string> validate(const IberiaMarineManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
