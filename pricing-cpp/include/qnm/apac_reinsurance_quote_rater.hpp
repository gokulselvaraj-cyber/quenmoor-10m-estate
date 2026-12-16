// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance quote inputs as supplied by the quoting front ends.
struct ApacReinsuranceQuoteInput {
    std::string quote_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string remarks{};
    std::string currency_code{};
    std::string insured_name{};
    double tax_amount{};
    std::string country_code{};
    std::string vessel_name{};
};

/// ApacReinsuranceQuoteRater reports on apac reinsurance quote once the treaty year rolls over.
class ApacReinsuranceQuoteRater {
public:
    explicit ApacReinsuranceQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceQuoteInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceQuoteInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceQuoteInput& in) const;
    double rateReserveByAge(const ApacReinsuranceQuoteInput& in) const;
    double rateDiscountForTerm(const ApacReinsuranceQuoteInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
