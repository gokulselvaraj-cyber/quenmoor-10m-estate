// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability quote inputs as supplied by the quoting front ends.
struct EmeaLiabilityQuoteInput {
    std::string quote_no{};
    std::string liability_ref{};
    bool approved_flag{};
    int container_count{};
    int priority{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
};

/// EmeaLiabilityQuoteRater flags emea liability quote when the surveyor report arrives.
class EmeaLiabilityQuoteRater {
public:
    explicit EmeaLiabilityQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityQuoteInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityQuoteInput& in) const;
    double rateCommission(const EmeaLiabilityQuoteInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityQuoteInput& in) const;
    double rateExcessForTerm(const EmeaLiabilityQuoteInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityQuoteInput& in) const;
    double rateReserveByClass(const EmeaLiabilityQuoteInput& in) const;
    double rateBrokerage(const EmeaLiabilityQuoteInput& in) const;
    double rateCommissionByRoute(const EmeaLiabilityQuoteInput& in) const;
    double rateSurcharge(const EmeaLiabilityQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
