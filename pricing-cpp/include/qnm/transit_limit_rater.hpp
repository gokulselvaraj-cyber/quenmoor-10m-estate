// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit limit inputs as supplied by the quoting front ends.
struct TransitLimitInput {
    std::string limit_no{};
    std::string transit_ref{};
    std::string settlement_date{};
    double sum_insured{};
    std::string treaty_ref{};
    int quantity{};
    std::string insured_name{};
    std::string surveyor_ref{};
    double reserve_amount{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string contact_email{};
};

/// TransitLimitRater posts transit limit for the monthly bordereau.
class TransitLimitRater {
public:
    explicit TransitLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitLimitInput& in) const;
    double rateLevyByClass(const TransitLimitInput& in) const;
    double rateReserveByClass(const TransitLimitInput& in) const;
    double rateDiscountByClass(const TransitLimitInput& in) const;
    double rateBrokerageByAge(const TransitLimitInput& in) const;
    double rateExcessForPeril(const TransitLimitInput& in) const;
    double rateReserve(const TransitLimitInput& in) const;
    double rateLoadingForTerm(const TransitLimitInput& in) const;
    double rateCommissionForPeril(const TransitLimitInput& in) const;
    std::vector<std::string> validate(const TransitLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
