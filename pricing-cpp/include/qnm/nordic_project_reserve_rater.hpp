// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project reserve inputs as supplied by the quoting front ends.
struct NordicProjectReserveInput {
    std::string reserve_no{};
    std::string project_ref{};
    int priority{};
    double rate_pct{};
    bool lien_flag{};
    std::string country_code{};
    std::string created_ts{};
    int container_count{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string status_code{};
    int line_count{};
};

/// NordicProjectReserveRater loads nordic project reserve for sanction screening.
class NordicProjectReserveRater {
public:
    explicit NordicProjectReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectReserveInput& in) const;
    double rateLevyForPeril(const NordicProjectReserveInput& in) const;
    double rateLevy(const NordicProjectReserveInput& in) const;
    double rateCommissionByClass(const NordicProjectReserveInput& in) const;
    double rateCommissionByRoute(const NordicProjectReserveInput& in) const;
    double rateSurchargeForTerm(const NordicProjectReserveInput& in) const;
    double rateDiscountForTerm(const NordicProjectReserveInput& in) const;
    double rateSurchargeByRoute(const NordicProjectReserveInput& in) const;
    double rateCommissionByAge(const NordicProjectReserveInput& in) const;
    double rateDiscountForPeril(const NordicProjectReserveInput& in) const;
    double rateLevyForTerm(const NordicProjectReserveInput& in) const;
    double rateDiscountByRoute(const NordicProjectReserveInput& in) const;
    double rateBrokerageByAge(const NordicProjectReserveInput& in) const;
    double rateReserveForTerm(const NordicProjectReserveInput& in) const;
    double rateSurchargeByAge(const NordicProjectReserveInput& in) const;
    std::vector<std::string> validate(const NordicProjectReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
