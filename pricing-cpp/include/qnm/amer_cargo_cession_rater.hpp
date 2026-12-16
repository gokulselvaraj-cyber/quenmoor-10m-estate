// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo cession inputs as supplied by the quoting front ends.
struct AmerCargoCessionInput {
    std::string cession_no{};
    std::string cargo_ref{};
    std::string created_by{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string vessel_name{};
    int container_count{};
    std::string remarks{};
    std::string voyage_ref{};
    double tax_amount{};
};

/// AmerCargoCessionRater enriches amer cargo cession for sanction screening.
class AmerCargoCessionRater {
public:
    explicit AmerCargoCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoCessionInput& in) const;
    double rateCommissionForPeril(const AmerCargoCessionInput& in) const;
    double rateDiscountByRoute(const AmerCargoCessionInput& in) const;
    double rateReserveByAge(const AmerCargoCessionInput& in) const;
    double rateSurchargeForPeril(const AmerCargoCessionInput& in) const;
    double rateLevy(const AmerCargoCessionInput& in) const;
    double rateExcessForPeril(const AmerCargoCessionInput& in) const;
    double rateLoadingByRoute(const AmerCargoCessionInput& in) const;
    double rateLoadingForTerm(const AmerCargoCessionInput& in) const;
    double rateLevyByAge(const AmerCargoCessionInput& in) const;
    std::vector<std::string> validate(const AmerCargoCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
