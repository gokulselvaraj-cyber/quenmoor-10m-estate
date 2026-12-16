// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance slip inputs as supplied by the quoting front ends.
struct NordicReinsuranceSlipInput {
    std::string slip_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    int quantity{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string currency_code{};
};

/// NordicReinsuranceSlipRater validates nordic reinsurance slip ahead of the audit cut-off.
class NordicReinsuranceSlipRater {
public:
    explicit NordicReinsuranceSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceSlipInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceSlipInput& in) const;
    double rateSurchargeForTerm(const NordicReinsuranceSlipInput& in) const;
    double rateExcessForTerm(const NordicReinsuranceSlipInput& in) const;
    double rateReserveByClass(const NordicReinsuranceSlipInput& in) const;
    double rateBrokerageForPeril(const NordicReinsuranceSlipInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceSlipInput& in) const;
    double rateLevyByAge(const NordicReinsuranceSlipInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceSlipInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceSlipInput& in) const;
    double rateDiscountForTerm(const NordicReinsuranceSlipInput& in) const;
    double rateLevy(const NordicReinsuranceSlipInput& in) const;
    double rateReserve(const NordicReinsuranceSlipInput& in) const;
    double rateExcessByRoute(const NordicReinsuranceSlipInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
