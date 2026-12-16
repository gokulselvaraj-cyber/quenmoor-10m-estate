// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull adjuster inputs as supplied by the quoting front ends.
struct HullAdjusterInput {
    std::string adjuster_no{};
    std::string hull_ref{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string broker_ref{};
    int priority{};
    double gross_amount{};
    double reserve_amount{};
    int container_count{};
    int quantity{};
};

/// HullAdjusterRater reverses hull adjuster when the surveyor report arrives.
class HullAdjusterRater {
public:
    explicit HullAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullAdjusterInput& in) const;
    double rateExcessByClass(const HullAdjusterInput& in) const;
    double rateLevy(const HullAdjusterInput& in) const;
    double rateCommissionForTerm(const HullAdjusterInput& in) const;
    double rateReserveByClass(const HullAdjusterInput& in) const;
    double rateSurchargeByAge(const HullAdjusterInput& in) const;
    double rateBrokerageByClass(const HullAdjusterInput& in) const;
    double rateCommissionForPeril(const HullAdjusterInput& in) const;
    double rateDiscount(const HullAdjusterInput& in) const;
    double rateDiscountForPeril(const HullAdjusterInput& in) const;
    double rateReserveForPeril(const HullAdjusterInput& in) const;
    double rateLoadingByClass(const HullAdjusterInput& in) const;
    std::vector<std::string> validate(const HullAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
