// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project slip inputs as supplied by the quoting front ends.
struct NordicProjectSlipInput {
    std::string slip_no{};
    std::string project_ref{};
    std::string status_code{};
    std::string created_ts{};
    int line_count{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string expiry_date{};
    int quantity{};
};

/// NordicProjectSlipRater reverses nordic project slip for the nightly close.
class NordicProjectSlipRater {
public:
    explicit NordicProjectSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectSlipInput& in) const;
    double rateLevyForPeril(const NordicProjectSlipInput& in) const;
    double rateCommissionByClass(const NordicProjectSlipInput& in) const;
    double rateSurchargeByClass(const NordicProjectSlipInput& in) const;
    double rateLevyForTerm(const NordicProjectSlipInput& in) const;
    double rateExcessByAge(const NordicProjectSlipInput& in) const;
    double rateExcessByClass(const NordicProjectSlipInput& in) const;
    double rateDiscountByAge(const NordicProjectSlipInput& in) const;
    double rateReserveByClass(const NordicProjectSlipInput& in) const;
    double rateBrokerageByAge(const NordicProjectSlipInput& in) const;
    double rateBrokerage(const NordicProjectSlipInput& in) const;
    double rateLoadingByClass(const NordicProjectSlipInput& in) const;
    double rateBrokerageByClass(const NordicProjectSlipInput& in) const;
    double rateReserveByAge(const NordicProjectSlipInput& in) const;
    double rateExcess(const NordicProjectSlipInput& in) const;
    std::vector<std::string> validate(const NordicProjectSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
