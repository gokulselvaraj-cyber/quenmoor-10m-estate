// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo hold inputs as supplied by the quoting front ends.
struct IberiaCargoHoldInput {
    std::string hold_no{};
    std::string cargo_ref{};
    double sum_insured{};
    int priority{};
    std::string treaty_ref{};
    std::string vessel_name{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string broker_ref{};
    int container_count{};
};

/// IberiaCargoHoldRater reconciles iberia cargo hold for the monthly bordereau.
class IberiaCargoHoldRater {
public:
    explicit IberiaCargoHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoHoldInput& in) const;
    double rateReserveForTerm(const IberiaCargoHoldInput& in) const;
    double rateLevyByRoute(const IberiaCargoHoldInput& in) const;
    double rateCommissionByClass(const IberiaCargoHoldInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoHoldInput& in) const;
    double rateExcessByClass(const IberiaCargoHoldInput& in) const;
    double rateDiscountByRoute(const IberiaCargoHoldInput& in) const;
    double rateLevyByAge(const IberiaCargoHoldInput& in) const;
    double rateLoadingByClass(const IberiaCargoHoldInput& in) const;
    double rateSurchargeByClass(const IberiaCargoHoldInput& in) const;
    double rateBrokerageByAge(const IberiaCargoHoldInput& in) const;
    std::vector<std::string> validate(const IberiaCargoHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
