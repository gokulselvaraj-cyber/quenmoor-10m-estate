// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland lineslip inputs as supplied by the quoting front ends.
struct AmerInlandLineslipInput {
    std::string lineslip_no{};
    std::string inland_ref{};
    std::string created_by{};
    double sum_insured{};
    int priority{};
    std::string broker_ref{};
    bool approved_flag{};
    double tax_amount{};
    double net_amount{};
    std::string status_code{};
    std::string country_code{};
    std::string vessel_name{};
    std::string settlement_date{};
};

/// AmerInlandLineslipRater reports on amer inland lineslip for sanction screening.
class AmerInlandLineslipRater {
public:
    explicit AmerInlandLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandLineslipInput& in) const;
    double rateBrokerageByRoute(const AmerInlandLineslipInput& in) const;
    double rateBrokerageForPeril(const AmerInlandLineslipInput& in) const;
    double rateCommissionByRoute(const AmerInlandLineslipInput& in) const;
    double rateExcess(const AmerInlandLineslipInput& in) const;
    double rateDiscountByAge(const AmerInlandLineslipInput& in) const;
    double rateReserveByRoute(const AmerInlandLineslipInput& in) const;
    double rateDiscountForPeril(const AmerInlandLineslipInput& in) const;
    double rateSurchargeByAge(const AmerInlandLineslipInput& in) const;
    double rateDiscountByClass(const AmerInlandLineslipInput& in) const;
    double rateLevyByClass(const AmerInlandLineslipInput& in) const;
    double rateSurchargeForPeril(const AmerInlandLineslipInput& in) const;
    std::vector<std::string> validate(const AmerInlandLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
