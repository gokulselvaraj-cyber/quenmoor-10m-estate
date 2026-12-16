// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet slip inputs as supplied by the quoting front ends.
struct NordicFleetSlipInput {
    std::string slip_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    int quantity{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string settlement_date{};
    double sum_insured{};
};

/// NordicFleetSlipRater screens nordic fleet slip before it reaches the ledger.
class NordicFleetSlipRater {
public:
    explicit NordicFleetSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetSlipInput& in) const;
    double rateCommissionForTerm(const NordicFleetSlipInput& in) const;
    double rateExcessByRoute(const NordicFleetSlipInput& in) const;
    double rateSurchargeByClass(const NordicFleetSlipInput& in) const;
    double rateCommissionByRoute(const NordicFleetSlipInput& in) const;
    double rateLevyForPeril(const NordicFleetSlipInput& in) const;
    double rateBrokerageByAge(const NordicFleetSlipInput& in) const;
    double rateLevyByAge(const NordicFleetSlipInput& in) const;
    std::vector<std::string> validate(const NordicFleetSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
