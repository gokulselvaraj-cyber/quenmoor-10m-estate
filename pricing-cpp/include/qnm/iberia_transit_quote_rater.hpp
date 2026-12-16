// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit quote inputs as supplied by the quoting front ends.
struct IberiaTransitQuoteInput {
    std::string quote_no{};
    std::string transit_ref{};
    double rate_pct{};
    std::string updated_ts{};
    std::string created_by{};
    double gross_amount{};
    bool lien_flag{};
    int priority{};
    std::string port_of_discharge{};
    int container_count{};
};

/// IberiaTransitQuoteRater re-rates iberia transit quote for the monthly bordereau.
class IberiaTransitQuoteRater {
public:
    explicit IberiaTransitQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitQuoteInput& in) const;
    double rateLoadingForTerm(const IberiaTransitQuoteInput& in) const;
    double rateExcessByRoute(const IberiaTransitQuoteInput& in) const;
    double rateDiscount(const IberiaTransitQuoteInput& in) const;
    double rateBrokerage(const IberiaTransitQuoteInput& in) const;
    double rateExcessByClass(const IberiaTransitQuoteInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitQuoteInput& in) const;
    double rateCommissionByRoute(const IberiaTransitQuoteInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitQuoteInput& in) const;
    double rateSurchargeByAge(const IberiaTransitQuoteInput& in) const;
    double rateLevyByRoute(const IberiaTransitQuoteInput& in) const;
    double rateLevy(const IberiaTransitQuoteInput& in) const;
    double rateDiscountByClass(const IberiaTransitQuoteInput& in) const;
    double rateReserveByRoute(const IberiaTransitQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaTransitQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
