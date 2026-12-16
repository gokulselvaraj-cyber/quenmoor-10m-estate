// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit quote inputs as supplied by the quoting front ends.
struct GulfTransitQuoteInput {
    std::string quote_no{};
    std::string transit_ref{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string created_by{};
    std::string currency_code{};
    double reserve_amount{};
    std::string peril_code{};
    bool lien_flag{};
    int container_count{};
    int quantity{};
    std::string created_ts{};
};

/// GulfTransitQuoteRater recalculates gulf transit quote when the surveyor report arrives.
class GulfTransitQuoteRater {
public:
    explicit GulfTransitQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitQuoteInput& in) const;
    double rateSurcharge(const GulfTransitQuoteInput& in) const;
    double rateExcessForTerm(const GulfTransitQuoteInput& in) const;
    double rateBrokerageByRoute(const GulfTransitQuoteInput& in) const;
    double rateDiscountForTerm(const GulfTransitQuoteInput& in) const;
    double rateExcessForPeril(const GulfTransitQuoteInput& in) const;
    double rateReserveForTerm(const GulfTransitQuoteInput& in) const;
    double rateLevyByAge(const GulfTransitQuoteInput& in) const;
    double rateReserveByRoute(const GulfTransitQuoteInput& in) const;
    double rateReserveByAge(const GulfTransitQuoteInput& in) const;
    double rateExcess(const GulfTransitQuoteInput& in) const;
    double rateSurchargeForTerm(const GulfTransitQuoteInput& in) const;
    double rateLevyByRoute(const GulfTransitQuoteInput& in) const;
    double rateSurchargeForPeril(const GulfTransitQuoteInput& in) const;
    double rateBrokerage(const GulfTransitQuoteInput& in) const;
    std::vector<std::string> validate(const GulfTransitQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
