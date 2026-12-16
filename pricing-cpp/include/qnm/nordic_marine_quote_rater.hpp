// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine quote inputs as supplied by the quoting front ends.
struct NordicMarineQuoteInput {
    std::string quote_no{};
    std::string marine_ref{};
    double net_amount{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string status_code{};
    int priority{};
    std::string settlement_date{};
};

/// NordicMarineQuoteRater archives nordic marine quote for the monthly bordereau.
class NordicMarineQuoteRater {
public:
    explicit NordicMarineQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineQuoteInput& in) const;
    double rateSurchargeForPeril(const NordicMarineQuoteInput& in) const;
    double rateCommissionForPeril(const NordicMarineQuoteInput& in) const;
    double rateExcessForTerm(const NordicMarineQuoteInput& in) const;
    double rateLevyForTerm(const NordicMarineQuoteInput& in) const;
    double rateExcessForPeril(const NordicMarineQuoteInput& in) const;
    double rateDiscountForPeril(const NordicMarineQuoteInput& in) const;
    double rateSurcharge(const NordicMarineQuoteInput& in) const;
    double rateDiscount(const NordicMarineQuoteInput& in) const;
    double rateCommissionByClass(const NordicMarineQuoteInput& in) const;
    double rateExcessByRoute(const NordicMarineQuoteInput& in) const;
    std::vector<std::string> validate(const NordicMarineQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
