// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet vessel inputs as supplied by the quoting front ends.
struct ApacFleetVesselInput {
    std::string vessel_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string updated_ts{};
    double net_amount{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string remarks{};
    double tax_amount{};
    std::string country_code{};
};

/// ApacFleetVesselRater flags apac fleet vessel so finance can reconcile.
class ApacFleetVesselRater {
public:
    explicit ApacFleetVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetVesselInput& in) const;
    double rateLoading(const ApacFleetVesselInput& in) const;
    double rateBrokerage(const ApacFleetVesselInput& in) const;
    double rateExcess(const ApacFleetVesselInput& in) const;
    double rateBrokerageForTerm(const ApacFleetVesselInput& in) const;
    double rateCommissionByAge(const ApacFleetVesselInput& in) const;
    double rateReserveByClass(const ApacFleetVesselInput& in) const;
    double rateSurchargeByClass(const ApacFleetVesselInput& in) const;
    double rateLoadingForTerm(const ApacFleetVesselInput& in) const;
    double rateBrokerageByRoute(const ApacFleetVesselInput& in) const;
    double rateReserveForTerm(const ApacFleetVesselInput& in) const;
    std::vector<std::string> validate(const ApacFleetVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
