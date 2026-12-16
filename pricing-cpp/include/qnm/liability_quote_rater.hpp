// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability quote inputs as supplied by the quoting front ends.
struct LiabilityQuoteInput {
    std::string quote_no{};
    std::string liability_ref{};
    double gross_amount{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    double tax_amount{};
    int quantity{};
    std::string effective_date{};
    int container_count{};
    double rate_pct{};
    std::string peril_code{};
};

/// LiabilityQuoteRater enriches liability quote for the claims handler queue.
class LiabilityQuoteRater {
public:
    explicit LiabilityQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityQuoteInput& in) const;
    double rateCommission(const LiabilityQuoteInput& in) const;
    double rateDiscount(const LiabilityQuoteInput& in) const;
    double rateLevyByClass(const LiabilityQuoteInput& in) const;
    double rateDiscountByRoute(const LiabilityQuoteInput& in) const;
    double rateSurchargeByAge(const LiabilityQuoteInput& in) const;
    double rateCommissionByRoute(const LiabilityQuoteInput& in) const;
    std::vector<std::string> validate(const LiabilityQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
