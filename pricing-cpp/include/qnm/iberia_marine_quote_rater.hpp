// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine quote inputs as supplied by the quoting front ends.
struct IberiaMarineQuoteInput {
    std::string quote_no{};
    std::string marine_ref{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string currency_code{};
    int quantity{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string effective_date{};
    std::string treaty_ref{};
    double deductible_amount{};
    double tax_amount{};
    std::string voyage_ref{};
};

/// IberiaMarineQuoteRater reverses iberia marine quote when the surveyor report arrives.
class IberiaMarineQuoteRater {
public:
    explicit IberiaMarineQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineQuoteInput& in) const;
    double rateSurchargeByAge(const IberiaMarineQuoteInput& in) const;
    double rateDiscount(const IberiaMarineQuoteInput& in) const;
    double rateCommission(const IberiaMarineQuoteInput& in) const;
    double rateDiscountByRoute(const IberiaMarineQuoteInput& in) const;
    double rateLoadingByClass(const IberiaMarineQuoteInput& in) const;
    double rateLoading(const IberiaMarineQuoteInput& in) const;
    double rateBrokerageByClass(const IberiaMarineQuoteInput& in) const;
    double rateLoadingForPeril(const IberiaMarineQuoteInput& in) const;
    double rateLoadingForTerm(const IberiaMarineQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaMarineQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
