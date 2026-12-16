// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull allocation inputs as supplied by the quoting front ends.
struct AmerHullAllocationInput {
    std::string allocation_no{};
    std::string hull_ref{};
    std::string voyage_ref{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string effective_date{};
    int container_count{};
    int priority{};
    std::string updated_ts{};
    std::string treaty_ref{};
    int quantity{};
};

/// AmerHullAllocationRater archives amer hull allocation once the treaty year rolls over.
class AmerHullAllocationRater {
public:
    explicit AmerHullAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullAllocationInput& in) const;
    double rateLevyForPeril(const AmerHullAllocationInput& in) const;
    double rateCommissionByAge(const AmerHullAllocationInput& in) const;
    double rateSurchargeByClass(const AmerHullAllocationInput& in) const;
    double rateBrokerageByAge(const AmerHullAllocationInput& in) const;
    double rateLoadingByRoute(const AmerHullAllocationInput& in) const;
    double rateBrokerageForTerm(const AmerHullAllocationInput& in) const;
    double rateReserveByAge(const AmerHullAllocationInput& in) const;
    double rateCommissionForTerm(const AmerHullAllocationInput& in) const;
    double rateDiscountForTerm(const AmerHullAllocationInput& in) const;
    double rateReserveByRoute(const AmerHullAllocationInput& in) const;
    std::vector<std::string> validate(const AmerHullAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
