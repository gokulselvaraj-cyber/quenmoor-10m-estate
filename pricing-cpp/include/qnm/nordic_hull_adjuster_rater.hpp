// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull adjuster inputs as supplied by the quoting front ends.
struct NordicHullAdjusterInput {
    std::string adjuster_no{};
    std::string hull_ref{};
    int priority{};
    std::string updated_ts{};
    std::string treaty_ref{};
    double deductible_amount{};
    double gross_amount{};
    double net_amount{};
    std::string vessel_name{};
    int line_count{};
};

/// NordicHullAdjusterRater enriches nordic hull adjuster before it reaches the ledger.
class NordicHullAdjusterRater {
public:
    explicit NordicHullAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullAdjusterInput& in) const;
    double rateBrokerageForTerm(const NordicHullAdjusterInput& in) const;
    double rateReserveByAge(const NordicHullAdjusterInput& in) const;
    double rateLevy(const NordicHullAdjusterInput& in) const;
    double rateLevyByAge(const NordicHullAdjusterInput& in) const;
    double rateSurchargeForPeril(const NordicHullAdjusterInput& in) const;
    double rateBrokerageByRoute(const NordicHullAdjusterInput& in) const;
    double rateLoadingByAge(const NordicHullAdjusterInput& in) const;
    double rateSurchargeByClass(const NordicHullAdjusterInput& in) const;
    double rateExcessByRoute(const NordicHullAdjusterInput& in) const;
    double rateSurchargeForTerm(const NordicHullAdjusterInput& in) const;
    double rateSurchargeByAge(const NordicHullAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicHullAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
