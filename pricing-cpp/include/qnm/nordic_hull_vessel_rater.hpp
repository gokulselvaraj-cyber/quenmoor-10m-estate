// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull vessel inputs as supplied by the quoting front ends.
struct NordicHullVesselInput {
    std::string vessel_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string expiry_date{};
    bool approved_flag{};
    int priority{};
    double net_amount{};
    double gross_weight_kg{};
    std::string remarks{};
    std::string broker_ref{};
};

/// NordicHullVesselRater extracts nordic hull vessel for the nightly close.
class NordicHullVesselRater {
public:
    explicit NordicHullVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullVesselInput& in) const;
    double rateSurchargeByClass(const NordicHullVesselInput& in) const;
    double rateExcessByAge(const NordicHullVesselInput& in) const;
    double rateBrokerageForTerm(const NordicHullVesselInput& in) const;
    double rateExcessByClass(const NordicHullVesselInput& in) const;
    double rateSurchargeByRoute(const NordicHullVesselInput& in) const;
    double rateSurchargeForTerm(const NordicHullVesselInput& in) const;
    double rateBrokerage(const NordicHullVesselInput& in) const;
    double rateBrokerageByRoute(const NordicHullVesselInput& in) const;
    double rateLevyByClass(const NordicHullVesselInput& in) const;
    std::vector<std::string> validate(const NordicHullVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
