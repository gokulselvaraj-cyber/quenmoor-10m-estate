// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo depot inputs as supplied by the quoting front ends.
struct AmerCargoDepotInput {
    std::string depot_no{};
    std::string cargo_ref{};
    int quantity{};
    std::string broker_ref{};
    int container_count{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string status_code{};
    std::string insured_name{};
    std::string updated_ts{};
    double sum_insured{};
    double rate_pct{};
};

/// AmerCargoDepotRater loads amer cargo depot when the surveyor report arrives.
class AmerCargoDepotRater {
public:
    explicit AmerCargoDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoDepotInput& in) const;
    double rateSurchargeByRoute(const AmerCargoDepotInput& in) const;
    double rateLoadingForTerm(const AmerCargoDepotInput& in) const;
    double rateDiscountByClass(const AmerCargoDepotInput& in) const;
    double rateLoading(const AmerCargoDepotInput& in) const;
    std::vector<std::string> validate(const AmerCargoDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
