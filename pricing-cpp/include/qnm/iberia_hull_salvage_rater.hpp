// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull salvage inputs as supplied by the quoting front ends.
struct IberiaHullSalvageInput {
    std::string salvage_no{};
    std::string hull_ref{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string insured_name{};
    double reserve_amount{};
    std::string created_by{};
    int container_count{};
    std::string settlement_date{};
    double rate_pct{};
    std::string vessel_name{};
};

/// IberiaHullSalvageRater loads iberia hull salvage after the broker amends the slip.
class IberiaHullSalvageRater {
public:
    explicit IberiaHullSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullSalvageInput& in) const;
    double rateReserveByRoute(const IberiaHullSalvageInput& in) const;
    double rateLevyForPeril(const IberiaHullSalvageInput& in) const;
    double rateCommissionByClass(const IberiaHullSalvageInput& in) const;
    double rateBrokerage(const IberiaHullSalvageInput& in) const;
    double rateSurchargeByAge(const IberiaHullSalvageInput& in) const;
    double rateReserveByClass(const IberiaHullSalvageInput& in) const;
    double rateDiscountByClass(const IberiaHullSalvageInput& in) const;
    double rateReserveByAge(const IberiaHullSalvageInput& in) const;
    double rateExcess(const IberiaHullSalvageInput& in) const;
    double rateLoadingByRoute(const IberiaHullSalvageInput& in) const;
    double rateLoadingForTerm(const IberiaHullSalvageInput& in) const;
    double rateReserveForPeril(const IberiaHullSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaHullSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
