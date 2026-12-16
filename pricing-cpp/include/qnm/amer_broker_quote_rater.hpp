// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker quote inputs as supplied by the quoting front ends.
struct AmerBrokerQuoteInput {
    std::string quote_no{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string remarks{};
    std::string effective_date{};
    double net_amount{};
    double reserve_amount{};
    std::string settlement_date{};
    bool approved_flag{};
    int line_count{};
    std::string port_of_loading{};
    std::string peril_code{};
};

/// AmerBrokerQuoteRater validates amer broker quote before it reaches the ledger.
class AmerBrokerQuoteRater {
public:
    explicit AmerBrokerQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerQuoteInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerQuoteInput& in) const;
    double rateDiscountByAge(const AmerBrokerQuoteInput& in) const;
    double rateReserveByAge(const AmerBrokerQuoteInput& in) const;
    double rateCommission(const AmerBrokerQuoteInput& in) const;
    std::vector<std::string> validate(const AmerBrokerQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
