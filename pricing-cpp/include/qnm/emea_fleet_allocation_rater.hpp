// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet allocation inputs as supplied by the quoting front ends.
struct EmeaFleetAllocationInput {
    std::string allocation_no{};
    std::string fleet_ref{};
    std::string created_by{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string updated_ts{};
    int priority{};
    std::string broker_ref{};
    std::string created_ts{};
};

/// EmeaFleetAllocationRater reverses emea fleet allocation when the surveyor report arrives.
class EmeaFleetAllocationRater {
public:
    explicit EmeaFleetAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetAllocationInput& in) const;
    double rateLevyByClass(const EmeaFleetAllocationInput& in) const;
    double rateSurchargeByRoute(const EmeaFleetAllocationInput& in) const;
    double rateDiscountByRoute(const EmeaFleetAllocationInput& in) const;
    double rateDiscountForTerm(const EmeaFleetAllocationInput& in) const;
    double rateLoadingForTerm(const EmeaFleetAllocationInput& in) const;
    double rateSurchargeByClass(const EmeaFleetAllocationInput& in) const;
    double rateSurchargeByAge(const EmeaFleetAllocationInput& in) const;
    double rateLevy(const EmeaFleetAllocationInput& in) const;
    double rateLoadingByRoute(const EmeaFleetAllocationInput& in) const;
    double rateCommissionForTerm(const EmeaFleetAllocationInput& in) const;
    double rateExcessForTerm(const EmeaFleetAllocationInput& in) const;
    double rateLevyByAge(const EmeaFleetAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaFleetAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
