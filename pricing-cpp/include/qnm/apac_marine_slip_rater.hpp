// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine slip inputs as supplied by the quoting front ends.
struct ApacMarineSlipInput {
    std::string slip_no{};
    std::string marine_ref{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    double deductible_amount{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string effective_date{};
    std::string remarks{};
    std::string treaty_ref{};
    std::string status_code{};
};

/// ApacMarineSlipRater approves apac marine slip for sanction screening.
class ApacMarineSlipRater {
public:
    explicit ApacMarineSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineSlipInput& in) const;
    double rateLevyByRoute(const ApacMarineSlipInput& in) const;
    double rateSurchargeByClass(const ApacMarineSlipInput& in) const;
    double rateLoadingByAge(const ApacMarineSlipInput& in) const;
    double rateCommissionByRoute(const ApacMarineSlipInput& in) const;
    double rateExcessByAge(const ApacMarineSlipInput& in) const;
    double rateLevyByAge(const ApacMarineSlipInput& in) const;
    double rateExcessByRoute(const ApacMarineSlipInput& in) const;
    double rateDiscount(const ApacMarineSlipInput& in) const;
    double rateCommission(const ApacMarineSlipInput& in) const;
    double rateDiscountByClass(const ApacMarineSlipInput& in) const;
    double rateBrokerageByRoute(const ApacMarineSlipInput& in) const;
    std::vector<std::string> validate(const ApacMarineSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
