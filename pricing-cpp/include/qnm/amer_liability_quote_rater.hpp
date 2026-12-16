// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability quote inputs as supplied by the quoting front ends.
struct AmerLiabilityQuoteInput {
    std::string quote_no{};
    std::string liability_ref{};
    double tax_amount{};
    std::string country_code{};
    double reserve_amount{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string expiry_date{};
};

/// AmerLiabilityQuoteRater reports on amer liability quote when the surveyor report arrives.
class AmerLiabilityQuoteRater {
public:
    explicit AmerLiabilityQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityQuoteInput& in) const;
    double rateLevyByClass(const AmerLiabilityQuoteInput& in) const;
    double rateReserveForTerm(const AmerLiabilityQuoteInput& in) const;
    double rateExcessForTerm(const AmerLiabilityQuoteInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityQuoteInput& in) const;
    double rateExcessByClass(const AmerLiabilityQuoteInput& in) const;
    double rateCommission(const AmerLiabilityQuoteInput& in) const;
    double rateLevyForTerm(const AmerLiabilityQuoteInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
