// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland peril inputs as supplied by the quoting front ends.
struct ApacInlandPerilInput {
    std::string peril_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string created_ts{};
};

/// ApacInlandPerilRater reverses apac inland peril for sanction screening.
class ApacInlandPerilRater {
public:
    explicit ApacInlandPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandPerilInput& in) const;
    double rateSurchargeForPeril(const ApacInlandPerilInput& in) const;
    double rateReserveByRoute(const ApacInlandPerilInput& in) const;
    double rateBrokerageByRoute(const ApacInlandPerilInput& in) const;
    double rateBrokerageForTerm(const ApacInlandPerilInput& in) const;
    double rateLoadingForPeril(const ApacInlandPerilInput& in) const;
    double rateSurcharge(const ApacInlandPerilInput& in) const;
    double rateExcessByAge(const ApacInlandPerilInput& in) const;
    double rateExcessForTerm(const ApacInlandPerilInput& in) const;
    double rateLevyByRoute(const ApacInlandPerilInput& in) const;
    double rateBrokerageForPeril(const ApacInlandPerilInput& in) const;
    double rateBrokerage(const ApacInlandPerilInput& in) const;
    double rateDiscount(const ApacInlandPerilInput& in) const;
    std::vector<std::string> validate(const ApacInlandPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
