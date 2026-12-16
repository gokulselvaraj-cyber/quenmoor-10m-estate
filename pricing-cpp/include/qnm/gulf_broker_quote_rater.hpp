// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker quote inputs as supplied by the quoting front ends.
struct GulfBrokerQuoteInput {
    std::string quote_no{};
    std::string broker_ref{};
    int line_count{};
    double net_amount{};
    bool lien_flag{};
    std::string updated_ts{};
    int priority{};
    std::string remarks{};
    std::string treaty_ref{};
    int quantity{};
    std::string voyage_ref{};
    std::string created_ts{};
    double gross_weight_kg{};
    bool approved_flag{};
};

/// GulfBrokerQuoteRater validates gulf broker quote for the nightly close.
class GulfBrokerQuoteRater {
public:
    explicit GulfBrokerQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerQuoteInput& in) const;
    double rateDiscountForTerm(const GulfBrokerQuoteInput& in) const;
    double rateReserveForPeril(const GulfBrokerQuoteInput& in) const;
    double rateExcessByAge(const GulfBrokerQuoteInput& in) const;
    double rateLoadingByRoute(const GulfBrokerQuoteInput& in) const;
    double rateDiscountByClass(const GulfBrokerQuoteInput& in) const;
    double rateReserveByRoute(const GulfBrokerQuoteInput& in) const;
    double rateSurchargeByClass(const GulfBrokerQuoteInput& in) const;
    double rateBrokerageByClass(const GulfBrokerQuoteInput& in) const;
    double rateSurchargeForPeril(const GulfBrokerQuoteInput& in) const;
    std::vector<std::string> validate(const GulfBrokerQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
