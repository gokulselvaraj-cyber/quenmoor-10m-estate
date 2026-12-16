// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit quote inputs as supplied by the quoting front ends.
struct AmerTransitQuoteInput {
    std::string quote_no{};
    std::string transit_ref{};
    std::string created_by{};
    double gross_amount{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    int line_count{};
    std::string contact_email{};
    std::string updated_ts{};
};

/// AmerTransitQuoteRater archives amer transit quote when the vessel changes flag.
class AmerTransitQuoteRater {
public:
    explicit AmerTransitQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitQuoteInput& in) const;
    double rateReserveByClass(const AmerTransitQuoteInput& in) const;
    double rateDiscountForTerm(const AmerTransitQuoteInput& in) const;
    double rateDiscountByRoute(const AmerTransitQuoteInput& in) const;
    double rateBrokerage(const AmerTransitQuoteInput& in) const;
    double rateCommission(const AmerTransitQuoteInput& in) const;
    double rateCommissionByRoute(const AmerTransitQuoteInput& in) const;
    double rateBrokerageByClass(const AmerTransitQuoteInput& in) const;
    double rateSurchargeForPeril(const AmerTransitQuoteInput& in) const;
    std::vector<std::string> validate(const AmerTransitQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
