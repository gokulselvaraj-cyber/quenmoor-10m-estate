// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet accumulation inputs as supplied by the quoting front ends.
struct IberiaFleetAccumulationInput {
    std::string accumulation_no{};
    std::string fleet_ref{};
    double net_amount{};
    int quantity{};
    std::string vessel_name{};
    std::string broker_ref{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string expiry_date{};
    double rate_pct{};
};

/// IberiaFleetAccumulationRater approves iberia fleet accumulation ahead of the audit cut-off.
class IberiaFleetAccumulationRater {
public:
    explicit IberiaFleetAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetAccumulationInput& in) const;
    double rateLoadingForTerm(const IberiaFleetAccumulationInput& in) const;
    double rateSurchargeByRoute(const IberiaFleetAccumulationInput& in) const;
    double rateCommissionForTerm(const IberiaFleetAccumulationInput& in) const;
    double rateReserve(const IberiaFleetAccumulationInput& in) const;
    double rateReserveByClass(const IberiaFleetAccumulationInput& in) const;
    double rateExcessByAge(const IberiaFleetAccumulationInput& in) const;
    double rateLoading(const IberiaFleetAccumulationInput& in) const;
    double rateExcessForPeril(const IberiaFleetAccumulationInput& in) const;
    double rateExcessByClass(const IberiaFleetAccumulationInput& in) const;
    double rateLoadingForPeril(const IberiaFleetAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaFleetAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
