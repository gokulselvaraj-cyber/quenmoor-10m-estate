// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit quote inputs as supplied by the quoting front ends.
struct ApacTransitQuoteInput {
    std::string quote_no{};
    std::string transit_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string peril_code{};
    int priority{};
    std::string insured_name{};
    std::string contact_email{};
    double deductible_amount{};
    bool approved_flag{};
    int container_count{};
};

/// ApacTransitQuoteRater loads apac transit quote when the surveyor report arrives.
class ApacTransitQuoteRater {
public:
    explicit ApacTransitQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitQuoteInput& in) const;
    double rateLevyByRoute(const ApacTransitQuoteInput& in) const;
    double rateCommissionByRoute(const ApacTransitQuoteInput& in) const;
    double rateReserveForPeril(const ApacTransitQuoteInput& in) const;
    double rateDiscountForPeril(const ApacTransitQuoteInput& in) const;
    double rateDiscountByClass(const ApacTransitQuoteInput& in) const;
    double rateLoadingByClass(const ApacTransitQuoteInput& in) const;
    double rateSurchargeForPeril(const ApacTransitQuoteInput& in) const;
    double rateBrokerageByRoute(const ApacTransitQuoteInput& in) const;
    double rateExcessByRoute(const ApacTransitQuoteInput& in) const;
    double rateExcess(const ApacTransitQuoteInput& in) const;
    double rateReserveByClass(const ApacTransitQuoteInput& in) const;
    double rateSurchargeForTerm(const ApacTransitQuoteInput& in) const;
    std::vector<std::string> validate(const ApacTransitQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
