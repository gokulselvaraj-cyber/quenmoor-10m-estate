// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet accumulation inputs as supplied by the quoting front ends.
struct NordicFleetAccumulationInput {
    std::string accumulation_no{};
    std::string fleet_ref{};
    double gross_amount{};
    int quantity{};
    double rate_pct{};
    int priority{};
    std::string created_ts{};
    std::string peril_code{};
    bool approved_flag{};
    std::string surveyor_ref{};
    bool lien_flag{};
};

/// NordicFleetAccumulationRater validates nordic fleet accumulation for the monthly bordereau.
class NordicFleetAccumulationRater {
public:
    explicit NordicFleetAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetAccumulationInput& in) const;
    double rateLevyByAge(const NordicFleetAccumulationInput& in) const;
    double rateCommissionByClass(const NordicFleetAccumulationInput& in) const;
    double rateBrokerageByRoute(const NordicFleetAccumulationInput& in) const;
    double rateCommission(const NordicFleetAccumulationInput& in) const;
    double rateDiscountByAge(const NordicFleetAccumulationInput& in) const;
    double rateLevyByRoute(const NordicFleetAccumulationInput& in) const;
    double rateReserveByAge(const NordicFleetAccumulationInput& in) const;
    double rateExcessForPeril(const NordicFleetAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicFleetAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
