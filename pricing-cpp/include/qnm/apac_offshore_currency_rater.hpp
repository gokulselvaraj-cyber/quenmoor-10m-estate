// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore currency inputs as supplied by the quoting front ends.
struct ApacOffshoreCurrencyInput {
    std::string currency_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    int quantity{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string updated_ts{};
    std::string currency_code{};
    int container_count{};
    std::string settlement_date{};
    double gross_amount{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string country_code{};
};

/// ApacOffshoreCurrencyRater archives apac offshore currency for the claims handler queue.
class ApacOffshoreCurrencyRater {
public:
    explicit ApacOffshoreCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreCurrencyInput& in) const;
    double rateCommissionByAge(const ApacOffshoreCurrencyInput& in) const;
    double rateCommission(const ApacOffshoreCurrencyInput& in) const;
    double rateExcessByClass(const ApacOffshoreCurrencyInput& in) const;
    double rateDiscountByRoute(const ApacOffshoreCurrencyInput& in) const;
    double rateLevyByClass(const ApacOffshoreCurrencyInput& in) const;
    double rateCommissionByClass(const ApacOffshoreCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
