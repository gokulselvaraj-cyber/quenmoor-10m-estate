// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet container inputs as supplied by the quoting front ends.
struct AmerFleetContainerInput {
    std::string container_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    std::string currency_code{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string insured_name{};
    std::string status_code{};
    double gross_weight_kg{};
    int container_count{};
};

/// AmerFleetContainerRater reverses amer fleet container for sanction screening.
class AmerFleetContainerRater {
public:
    explicit AmerFleetContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetContainerInput& in) const;
    double rateCommissionByRoute(const AmerFleetContainerInput& in) const;
    double rateExcessByRoute(const AmerFleetContainerInput& in) const;
    double rateLoadingByAge(const AmerFleetContainerInput& in) const;
    double rateBrokerage(const AmerFleetContainerInput& in) const;
    double rateReserveForTerm(const AmerFleetContainerInput& in) const;
    double rateDiscountByClass(const AmerFleetContainerInput& in) const;
    double rateBrokerageByRoute(const AmerFleetContainerInput& in) const;
    double rateSurchargeByClass(const AmerFleetContainerInput& in) const;
    std::vector<std::string> validate(const AmerFleetContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
