// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance accumulation inputs as supplied by the quoting front ends.
struct NordicReinsuranceAccumulationInput {
    std::string accumulation_no{};
    std::string reinsurance_ref{};
    int priority{};
    std::string vessel_name{};
    int line_count{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    double net_amount{};
    int container_count{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string insured_name{};
};

/// NordicReinsuranceAccumulationRater reports on nordic reinsurance accumulation before it reaches the ledger.
class NordicReinsuranceAccumulationRater {
public:
    explicit NordicReinsuranceAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceAccumulationInput& in) const;
    double rateExcessForPeril(const NordicReinsuranceAccumulationInput& in) const;
    double rateReserveByAge(const NordicReinsuranceAccumulationInput& in) const;
    double rateCommission(const NordicReinsuranceAccumulationInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceAccumulationInput& in) const;
    double rateLevyByAge(const NordicReinsuranceAccumulationInput& in) const;
    double rateBrokerageForPeril(const NordicReinsuranceAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
