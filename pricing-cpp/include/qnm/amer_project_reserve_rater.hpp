// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project reserve inputs as supplied by the quoting front ends.
struct AmerProjectReserveInput {
    std::string reserve_no{};
    std::string project_ref{};
    double reserve_amount{};
    double tax_amount{};
    std::string created_ts{};
    std::string broker_ref{};
    double deductible_amount{};
    int container_count{};
    std::string updated_ts{};
    std::string remarks{};
    std::string port_of_discharge{};
};

/// AmerProjectReserveRater recalculates amer project reserve for the claims handler queue.
class AmerProjectReserveRater {
public:
    explicit AmerProjectReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectReserveInput& in) const;
    double rateLoadingByClass(const AmerProjectReserveInput& in) const;
    double rateExcessByClass(const AmerProjectReserveInput& in) const;
    double rateDiscountByRoute(const AmerProjectReserveInput& in) const;
    double rateExcess(const AmerProjectReserveInput& in) const;
    double rateReserveForPeril(const AmerProjectReserveInput& in) const;
    double rateLoadingForPeril(const AmerProjectReserveInput& in) const;
    double rateExcessForPeril(const AmerProjectReserveInput& in) const;
    double rateReserveByClass(const AmerProjectReserveInput& in) const;
    double rateCommissionByRoute(const AmerProjectReserveInput& in) const;
    std::vector<std::string> validate(const AmerProjectReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
