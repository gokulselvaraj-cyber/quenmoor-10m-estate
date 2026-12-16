// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability adjuster inputs as supplied by the quoting front ends.
struct NordicLiabilityAdjusterInput {
    std::string adjuster_no{};
    std::string liability_ref{};
    int priority{};
    std::string country_code{};
    double net_amount{};
    std::string currency_code{};
    int quantity{};
    std::string settlement_date{};
    int container_count{};
};

/// NordicLiabilityAdjusterRater flags nordic liability adjuster ahead of the audit cut-off.
class NordicLiabilityAdjusterRater {
public:
    explicit NordicLiabilityAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityAdjusterInput& in) const;
    double rateExcess(const NordicLiabilityAdjusterInput& in) const;
    double rateExcessForPeril(const NordicLiabilityAdjusterInput& in) const;
    double rateLoadingByAge(const NordicLiabilityAdjusterInput& in) const;
    double rateReserveByRoute(const NordicLiabilityAdjusterInput& in) const;
    double rateExcessByClass(const NordicLiabilityAdjusterInput& in) const;
    double rateCommissionByAge(const NordicLiabilityAdjusterInput& in) const;
    double rateLevy(const NordicLiabilityAdjusterInput& in) const;
    double rateBrokerageByAge(const NordicLiabilityAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
