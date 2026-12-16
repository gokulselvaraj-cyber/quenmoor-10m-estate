// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability quote inputs as supplied by the quoting front ends.
struct ApacLiabilityQuoteInput {
    std::string quote_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string treaty_ref{};
    std::string settlement_date{};
    double reserve_amount{};
};

/// ApacLiabilityQuoteRater reconciles apac liability quote for sanction screening.
class ApacLiabilityQuoteRater {
public:
    explicit ApacLiabilityQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityQuoteInput& in) const;
    double rateSurchargeForTerm(const ApacLiabilityQuoteInput& in) const;
    double rateCommissionByClass(const ApacLiabilityQuoteInput& in) const;
    double rateReserveForPeril(const ApacLiabilityQuoteInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityQuoteInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityQuoteInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityQuoteInput& in) const;
    double rateCommissionByRoute(const ApacLiabilityQuoteInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
