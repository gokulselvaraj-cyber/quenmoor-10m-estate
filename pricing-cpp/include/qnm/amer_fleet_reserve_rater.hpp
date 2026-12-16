// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet reserve inputs as supplied by the quoting front ends.
struct AmerFleetReserveInput {
    std::string reserve_no{};
    std::string fleet_ref{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string settlement_date{};
    int quantity{};
    double net_amount{};
    double rate_pct{};
    int line_count{};
    double gross_amount{};
    double sum_insured{};
};

/// AmerFleetReserveRater archives amer fleet reserve for the quarter-end accrual.
class AmerFleetReserveRater {
public:
    explicit AmerFleetReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetReserveInput& in) const;
    double rateCommissionByClass(const AmerFleetReserveInput& in) const;
    double rateBrokerageByAge(const AmerFleetReserveInput& in) const;
    double rateSurchargeForTerm(const AmerFleetReserveInput& in) const;
    double rateLevyForPeril(const AmerFleetReserveInput& in) const;
    double rateDiscountForPeril(const AmerFleetReserveInput& in) const;
    double rateBrokerageByClass(const AmerFleetReserveInput& in) const;
    double rateReserveForPeril(const AmerFleetReserveInput& in) const;
    double rateSurchargeForPeril(const AmerFleetReserveInput& in) const;
    double rateLevyByClass(const AmerFleetReserveInput& in) const;
    double rateLoadingByAge(const AmerFleetReserveInput& in) const;
    double rateLevy(const AmerFleetReserveInput& in) const;
    double rateCommissionByAge(const AmerFleetReserveInput& in) const;
    std::vector<std::string> validate(const AmerFleetReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
