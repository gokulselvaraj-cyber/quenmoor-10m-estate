// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore slip inputs as supplied by the quoting front ends.
struct AmerOffshoreSlipInput {
    std::string slip_no{};
    std::string offshore_ref{};
    int line_count{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string created_ts{};
    bool approved_flag{};
    std::string remarks{};
    std::string vessel_name{};
    std::string created_by{};
    std::string broker_ref{};
    std::string settlement_date{};
    bool lien_flag{};
};

/// AmerOffshoreSlipRater flags amer offshore slip for the quarter-end accrual.
class AmerOffshoreSlipRater {
public:
    explicit AmerOffshoreSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreSlipInput& in) const;
    double rateExcessForPeril(const AmerOffshoreSlipInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreSlipInput& in) const;
    double rateReserveByRoute(const AmerOffshoreSlipInput& in) const;
    double rateSurchargeByAge(const AmerOffshoreSlipInput& in) const;
    double rateReserveByClass(const AmerOffshoreSlipInput& in) const;
    double rateLoadingForTerm(const AmerOffshoreSlipInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreSlipInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreSlipInput& in) const;
    double rateBrokerageForPeril(const AmerOffshoreSlipInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreSlipInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreSlipInput& in) const;
    double rateExcess(const AmerOffshoreSlipInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
