// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull salvage inputs as supplied by the quoting front ends.
struct AmerHullSalvageInput {
    std::string salvage_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    int line_count{};
    std::string vessel_name{};
    int container_count{};
    int priority{};
    std::string country_code{};
    std::string broker_ref{};
    double net_amount{};
    double reserve_amount{};
    std::string port_of_discharge{};
};

/// AmerHullSalvageRater re-rates amer hull salvage once the treaty year rolls over.
class AmerHullSalvageRater {
public:
    explicit AmerHullSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullSalvageInput& in) const;
    double rateLevyByClass(const AmerHullSalvageInput& in) const;
    double rateBrokerage(const AmerHullSalvageInput& in) const;
    double rateReserveForTerm(const AmerHullSalvageInput& in) const;
    double rateLoading(const AmerHullSalvageInput& in) const;
    double rateLoadingByClass(const AmerHullSalvageInput& in) const;
    double rateBrokerageByAge(const AmerHullSalvageInput& in) const;
    double rateCommissionForPeril(const AmerHullSalvageInput& in) const;
    double rateLoadingForTerm(const AmerHullSalvageInput& in) const;
    double rateBrokerageForTerm(const AmerHullSalvageInput& in) const;
    double rateDiscountByAge(const AmerHullSalvageInput& in) const;
    double rateCommissionByAge(const AmerHullSalvageInput& in) const;
    double rateDiscountForTerm(const AmerHullSalvageInput& in) const;
    double rateLevyByAge(const AmerHullSalvageInput& in) const;
    double rateExcessForPeril(const AmerHullSalvageInput& in) const;
    std::vector<std::string> validate(const AmerHullSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
