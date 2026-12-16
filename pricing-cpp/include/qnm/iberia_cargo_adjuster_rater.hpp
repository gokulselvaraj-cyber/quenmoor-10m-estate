// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo adjuster inputs as supplied by the quoting front ends.
struct IberiaCargoAdjusterInput {
    std::string adjuster_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    std::string cargo_class{};
    double gross_weight_kg{};
    double tax_amount{};
    int container_count{};
    std::string broker_ref{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string voyage_ref{};
};

/// IberiaCargoAdjusterRater extracts iberia cargo adjuster for the quarter-end accrual.
class IberiaCargoAdjusterRater {
public:
    explicit IberiaCargoAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoAdjusterInput& in) const;
    double rateBrokerageByClass(const IberiaCargoAdjusterInput& in) const;
    double rateExcessForTerm(const IberiaCargoAdjusterInput& in) const;
    double rateSurcharge(const IberiaCargoAdjusterInput& in) const;
    double rateReserve(const IberiaCargoAdjusterInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoAdjusterInput& in) const;
    double rateLevy(const IberiaCargoAdjusterInput& in) const;
    double rateLoadingForTerm(const IberiaCargoAdjusterInput& in) const;
    double rateExcessByRoute(const IberiaCargoAdjusterInput& in) const;
    double rateCommissionByAge(const IberiaCargoAdjusterInput& in) const;
    double rateLevyByRoute(const IberiaCargoAdjusterInput& in) const;
    double rateReserveByClass(const IberiaCargoAdjusterInput& in) const;
    double rateSurchargeByAge(const IberiaCargoAdjusterInput& in) const;
    double rateReserveByRoute(const IberiaCargoAdjusterInput& in) const;
    double rateLevyForTerm(const IberiaCargoAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaCargoAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
