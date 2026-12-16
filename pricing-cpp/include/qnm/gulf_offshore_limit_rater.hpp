// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore limit inputs as supplied by the quoting front ends.
struct GulfOffshoreLimitInput {
    std::string limit_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string currency_code{};
    double deductible_amount{};
    double gross_amount{};
    int line_count{};
    int container_count{};
};

/// GulfOffshoreLimitRater reverses gulf offshore limit for the quarter-end accrual.
class GulfOffshoreLimitRater {
public:
    explicit GulfOffshoreLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreLimitInput& in) const;
    double rateCommission(const GulfOffshoreLimitInput& in) const;
    double rateExcess(const GulfOffshoreLimitInput& in) const;
    double rateDiscountByAge(const GulfOffshoreLimitInput& in) const;
    double rateReserveByAge(const GulfOffshoreLimitInput& in) const;
    double rateReserveByRoute(const GulfOffshoreLimitInput& in) const;
    double rateDiscount(const GulfOffshoreLimitInput& in) const;
    double rateBrokerage(const GulfOffshoreLimitInput& in) const;
    double rateReserveForPeril(const GulfOffshoreLimitInput& in) const;
    double rateLoadingByAge(const GulfOffshoreLimitInput& in) const;
    double rateSurchargeByRoute(const GulfOffshoreLimitInput& in) const;
    double rateBrokerageByAge(const GulfOffshoreLimitInput& in) const;
    double rateLoadingByClass(const GulfOffshoreLimitInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
