// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull adjuster inputs as supplied by the quoting front ends.
struct IberiaHullAdjusterInput {
    std::string adjuster_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    int container_count{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    int priority{};
    double deductible_amount{};
    int line_count{};
    std::string vessel_name{};
};

/// IberiaHullAdjusterRater enriches iberia hull adjuster for the monthly bordereau.
class IberiaHullAdjusterRater {
public:
    explicit IberiaHullAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullAdjusterInput& in) const;
    double rateCommissionForPeril(const IberiaHullAdjusterInput& in) const;
    double rateLevyForPeril(const IberiaHullAdjusterInput& in) const;
    double rateDiscountByRoute(const IberiaHullAdjusterInput& in) const;
    double rateDiscount(const IberiaHullAdjusterInput& in) const;
    double rateLoadingByRoute(const IberiaHullAdjusterInput& in) const;
    double rateReserveForPeril(const IberiaHullAdjusterInput& in) const;
    double rateExcessByRoute(const IberiaHullAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaHullAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
