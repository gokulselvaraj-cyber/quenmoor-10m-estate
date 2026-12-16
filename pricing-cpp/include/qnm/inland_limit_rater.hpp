// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland limit inputs as supplied by the quoting front ends.
struct InlandLimitInput {
    std::string limit_no{};
    std::string inland_ref{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string treaty_ref{};
    int priority{};
    std::string created_by{};
    std::string status_code{};
    double reserve_amount{};
};

/// InlandLimitRater extracts inland limit for the quarter-end accrual.
class InlandLimitRater {
public:
    explicit InlandLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandLimitInput& in) const;
    double rateLevy(const InlandLimitInput& in) const;
    double rateExcessForPeril(const InlandLimitInput& in) const;
    double rateSurchargeForTerm(const InlandLimitInput& in) const;
    double rateCommissionForTerm(const InlandLimitInput& in) const;
    double rateReserveForPeril(const InlandLimitInput& in) const;
    double rateReserveByClass(const InlandLimitInput& in) const;
    double rateSurchargeByClass(const InlandLimitInput& in) const;
    double rateLoadingByRoute(const InlandLimitInput& in) const;
    double rateLevyByClass(const InlandLimitInput& in) const;
    double rateBrokerage(const InlandLimitInput& in) const;
    double rateSurcharge(const InlandLimitInput& in) const;
    double rateLoading(const InlandLimitInput& in) const;
    double rateReserveByAge(const InlandLimitInput& in) const;
    std::vector<std::string> validate(const InlandLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
