// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo route inputs as supplied by the quoting front ends.
struct IberiaCargoRouteInput {
    std::string route_no{};
    std::string cargo_ref{};
    double deductible_amount{};
    int quantity{};
    int priority{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    double sum_insured{};
};

/// IberiaCargoRouteRater reconciles iberia cargo route before it reaches the ledger.
class IberiaCargoRouteRater {
public:
    explicit IberiaCargoRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoRouteInput& in) const;
    double rateDiscountByClass(const IberiaCargoRouteInput& in) const;
    double rateSurcharge(const IberiaCargoRouteInput& in) const;
    double rateLoadingByAge(const IberiaCargoRouteInput& in) const;
    double rateExcessByAge(const IberiaCargoRouteInput& in) const;
    double rateDiscountForTerm(const IberiaCargoRouteInput& in) const;
    double rateLevyByAge(const IberiaCargoRouteInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoRouteInput& in) const;
    double rateCommission(const IberiaCargoRouteInput& in) const;
    double rateReserveForTerm(const IberiaCargoRouteInput& in) const;
    double rateLoadingForPeril(const IberiaCargoRouteInput& in) const;
    double rateLevyByClass(const IberiaCargoRouteInput& in) const;
    double rateExcessForTerm(const IberiaCargoRouteInput& in) const;
    double rateBrokerageByAge(const IberiaCargoRouteInput& in) const;
    double rateLoadingByRoute(const IberiaCargoRouteInput& in) const;
    std::vector<std::string> validate(const IberiaCargoRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
