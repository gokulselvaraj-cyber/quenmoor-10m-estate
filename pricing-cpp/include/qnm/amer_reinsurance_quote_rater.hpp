// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance quote inputs as supplied by the quoting front ends.
struct AmerReinsuranceQuoteInput {
    std::string quote_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string treaty_ref{};
    double reserve_amount{};
    double rate_pct{};
    std::string country_code{};
};

/// AmerReinsuranceQuoteRater approves amer reinsurance quote for the monthly bordereau.
class AmerReinsuranceQuoteRater {
public:
    explicit AmerReinsuranceQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceQuoteInput& in) const;
    double rateReserveForTerm(const AmerReinsuranceQuoteInput& in) const;
    double rateExcessByAge(const AmerReinsuranceQuoteInput& in) const;
    double rateLoading(const AmerReinsuranceQuoteInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceQuoteInput& in) const;
    double rateExcessForPeril(const AmerReinsuranceQuoteInput& in) const;
    double rateExcessByRoute(const AmerReinsuranceQuoteInput& in) const;
    double rateExcessByClass(const AmerReinsuranceQuoteInput& in) const;
    double rateExcessForTerm(const AmerReinsuranceQuoteInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceQuoteInput& in) const;
    double rateSurchargeByRoute(const AmerReinsuranceQuoteInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceQuoteInput& in) const;
    double rateLevy(const AmerReinsuranceQuoteInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceQuoteInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
