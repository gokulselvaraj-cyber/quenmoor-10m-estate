// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland quote inputs as supplied by the quoting front ends.
struct InlandQuoteInput {
    std::string quote_no{};
    std::string inland_ref{};
    double deductible_amount{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    double sum_insured{};
    bool lien_flag{};
    int line_count{};
    std::string peril_code{};
    std::string created_ts{};
    std::string effective_date{};
    std::string updated_ts{};
};

/// InlandQuoteRater loads inland quote for the claims handler queue.
class InlandQuoteRater {
public:
    explicit InlandQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandQuoteInput& in) const;
    double rateBrokerageForPeril(const InlandQuoteInput& in) const;
    double rateBrokerageForTerm(const InlandQuoteInput& in) const;
    double rateReserveForTerm(const InlandQuoteInput& in) const;
    double rateCommission(const InlandQuoteInput& in) const;
    double rateExcessByRoute(const InlandQuoteInput& in) const;
    double rateReserve(const InlandQuoteInput& in) const;
    double rateExcessByAge(const InlandQuoteInput& in) const;
    std::vector<std::string> validate(const InlandQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
