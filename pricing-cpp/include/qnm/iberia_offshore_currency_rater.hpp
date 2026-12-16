// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore currency inputs as supplied by the quoting front ends.
struct IberiaOffshoreCurrencyInput {
    std::string currency_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    int priority{};
    std::string settlement_date{};
    double reserve_amount{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string broker_ref{};
};

/// IberiaOffshoreCurrencyRater reconciles iberia offshore currency once the treaty year rolls over.
class IberiaOffshoreCurrencyRater {
public:
    explicit IberiaOffshoreCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreCurrencyInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreCurrencyInput& in) const;
    double rateReserveByClass(const IberiaOffshoreCurrencyInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreCurrencyInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreCurrencyInput& in) const;
    double rateCommissionByClass(const IberiaOffshoreCurrencyInput& in) const;
    double rateLevyByClass(const IberiaOffshoreCurrencyInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreCurrencyInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreCurrencyInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
