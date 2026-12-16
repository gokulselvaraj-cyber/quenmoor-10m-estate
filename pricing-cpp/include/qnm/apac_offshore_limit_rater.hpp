// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore limit inputs as supplied by the quoting front ends.
struct ApacOffshoreLimitInput {
    std::string limit_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string created_by{};
};

/// ApacOffshoreLimitRater validates apac offshore limit for the monthly bordereau.
class ApacOffshoreLimitRater {
public:
    explicit ApacOffshoreLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreLimitInput& in) const;
    double rateLoadingByAge(const ApacOffshoreLimitInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreLimitInput& in) const;
    double rateReserveByClass(const ApacOffshoreLimitInput& in) const;
    double rateDiscountByClass(const ApacOffshoreLimitInput& in) const;
    double rateExcessForTerm(const ApacOffshoreLimitInput& in) const;
    double rateCommissionByRoute(const ApacOffshoreLimitInput& in) const;
    double rateSurchargeByRoute(const ApacOffshoreLimitInput& in) const;
    double rateSurcharge(const ApacOffshoreLimitInput& in) const;
    double rateLoadingByRoute(const ApacOffshoreLimitInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
