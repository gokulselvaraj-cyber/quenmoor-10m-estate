// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance quote inputs as supplied by the quoting front ends.
struct ReinsuranceQuoteInput {
    std::string quote_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    bool lien_flag{};
    int container_count{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string currency_code{};
    double net_amount{};
    double deductible_amount{};
    std::string effective_date{};
    int line_count{};
    std::string status_code{};
};

/// ReinsuranceQuoteRater reverses reinsurance quote once the treaty year rolls over.
class ReinsuranceQuoteRater {
public:
    explicit ReinsuranceQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceQuoteInput& in) const;
    double rateReserveByAge(const ReinsuranceQuoteInput& in) const;
    double rateSurchargeByClass(const ReinsuranceQuoteInput& in) const;
    double rateCommissionForTerm(const ReinsuranceQuoteInput& in) const;
    double rateBrokerageByClass(const ReinsuranceQuoteInput& in) const;
    double rateSurcharge(const ReinsuranceQuoteInput& in) const;
    double rateSurchargeByAge(const ReinsuranceQuoteInput& in) const;
    double rateLevyForTerm(const ReinsuranceQuoteInput& in) const;
    double rateExcessByRoute(const ReinsuranceQuoteInput& in) const;
    double rateBrokerageByRoute(const ReinsuranceQuoteInput& in) const;
    double rateDiscountByRoute(const ReinsuranceQuoteInput& in) const;
    double rateCommission(const ReinsuranceQuoteInput& in) const;
    double rateSurchargeForTerm(const ReinsuranceQuoteInput& in) const;
    double rateLevy(const ReinsuranceQuoteInput& in) const;
    double rateBrokerageForTerm(const ReinsuranceQuoteInput& in) const;
    std::vector<std::string> validate(const ReinsuranceQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
