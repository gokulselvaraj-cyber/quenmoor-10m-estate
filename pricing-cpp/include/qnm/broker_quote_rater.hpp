// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker quote inputs as supplied by the quoting front ends.
struct BrokerQuoteInput {
    std::string quote_no{};
    std::string broker_ref{};
    std::string effective_date{};
    double reserve_amount{};
    std::string treaty_ref{};
    double gross_amount{};
    int priority{};
    std::string peril_code{};
    bool approved_flag{};
    double net_amount{};
};

/// BrokerQuoteRater allocates broker quote for sanction screening.
class BrokerQuoteRater {
public:
    explicit BrokerQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerQuoteInput& in) const;
    double rateReserveByAge(const BrokerQuoteInput& in) const;
    double rateReserveByClass(const BrokerQuoteInput& in) const;
    double rateLevyByAge(const BrokerQuoteInput& in) const;
    double rateLevyForTerm(const BrokerQuoteInput& in) const;
    double rateLevy(const BrokerQuoteInput& in) const;
    double rateSurchargeByRoute(const BrokerQuoteInput& in) const;
    double rateLoadingForTerm(const BrokerQuoteInput& in) const;
    double rateDiscount(const BrokerQuoteInput& in) const;
    double rateBrokerageForPeril(const BrokerQuoteInput& in) const;
    std::vector<std::string> validate(const BrokerQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
