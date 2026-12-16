// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine slip inputs as supplied by the quoting front ends.
struct NordicMarineSlipInput {
    std::string slip_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string expiry_date{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string effective_date{};
    int priority{};
    std::string settlement_date{};
    std::string status_code{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string created_ts{};
    std::string broker_ref{};
};

/// NordicMarineSlipRater re-rates nordic marine slip ahead of the audit cut-off.
class NordicMarineSlipRater {
public:
    explicit NordicMarineSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineSlipInput& in) const;
    double rateLoading(const NordicMarineSlipInput& in) const;
    double rateExcessForTerm(const NordicMarineSlipInput& in) const;
    double rateDiscountByClass(const NordicMarineSlipInput& in) const;
    double rateExcess(const NordicMarineSlipInput& in) const;
    double rateLoadingByRoute(const NordicMarineSlipInput& in) const;
    double rateLoadingForTerm(const NordicMarineSlipInput& in) const;
    double rateBrokerageForTerm(const NordicMarineSlipInput& in) const;
    double rateCommissionByClass(const NordicMarineSlipInput& in) const;
    double rateSurcharge(const NordicMarineSlipInput& in) const;
    double rateReserveForPeril(const NordicMarineSlipInput& in) const;
    double rateSurchargeByClass(const NordicMarineSlipInput& in) const;
    std::vector<std::string> validate(const NordicMarineSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
