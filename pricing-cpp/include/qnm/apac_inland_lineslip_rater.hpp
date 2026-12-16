// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland lineslip inputs as supplied by the quoting front ends.
struct ApacInlandLineslipInput {
    std::string lineslip_no{};
    std::string inland_ref{};
    std::string created_by{};
    std::string voyage_ref{};
    double sum_insured{};
    double net_amount{};
    std::string settlement_date{};
    bool cancelled_flag{};
    bool approved_flag{};
};

/// ApacInlandLineslipRater enriches apac inland lineslip for the claims handler queue.
class ApacInlandLineslipRater {
public:
    explicit ApacInlandLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandLineslipInput& in) const;
    double rateLoadingByAge(const ApacInlandLineslipInput& in) const;
    double rateDiscountByClass(const ApacInlandLineslipInput& in) const;
    double rateDiscountForPeril(const ApacInlandLineslipInput& in) const;
    double rateReserveByAge(const ApacInlandLineslipInput& in) const;
    double rateDiscountForTerm(const ApacInlandLineslipInput& in) const;
    double rateExcessForPeril(const ApacInlandLineslipInput& in) const;
    std::vector<std::string> validate(const ApacInlandLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
