// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance quote inputs as supplied by the quoting front ends.
struct IberiaReinsuranceQuoteInput {
    std::string quote_no{};
    std::string reinsurance_ref{};
    int quantity{};
    double sum_insured{};
    std::string effective_date{};
    double deductible_amount{};
    std::string peril_code{};
    double rate_pct{};
    std::string contact_email{};
    std::string cargo_class{};
};

/// IberiaReinsuranceQuoteRater archives iberia reinsurance quote when the surveyor report arrives.
class IberiaReinsuranceQuoteRater {
public:
    explicit IberiaReinsuranceQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceQuoteInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceQuoteInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceQuoteInput& in) const;
    double rateExcessByRoute(const IberiaReinsuranceQuoteInput& in) const;
    double rateReserve(const IberiaReinsuranceQuoteInput& in) const;
    double rateCommission(const IberiaReinsuranceQuoteInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceQuoteInput& in) const;
    double rateCommissionForTerm(const IberiaReinsuranceQuoteInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceQuoteInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceQuoteInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceQuoteInput& in) const;
    double rateCommissionByAge(const IberiaReinsuranceQuoteInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
