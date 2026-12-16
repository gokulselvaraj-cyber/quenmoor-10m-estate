// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore currency inputs as supplied by the quoting front ends.
struct NordicOffshoreCurrencyInput {
    std::string currency_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    std::string contact_email{};
    std::string voyage_ref{};
    double deductible_amount{};
    double net_amount{};
    double reserve_amount{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string status_code{};
    double gross_amount{};
    double tax_amount{};
    std::string peril_code{};
};

/// NordicOffshoreCurrencyRater reports on nordic offshore currency for the monthly bordereau.
class NordicOffshoreCurrencyRater {
public:
    explicit NordicOffshoreCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreCurrencyInput& in) const;
    double rateBrokerageByAge(const NordicOffshoreCurrencyInput& in) const;
    double rateLoadingByAge(const NordicOffshoreCurrencyInput& in) const;
    double rateLevyByClass(const NordicOffshoreCurrencyInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreCurrencyInput& in) const;
    double rateExcessByRoute(const NordicOffshoreCurrencyInput& in) const;
    double rateDiscountByClass(const NordicOffshoreCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
