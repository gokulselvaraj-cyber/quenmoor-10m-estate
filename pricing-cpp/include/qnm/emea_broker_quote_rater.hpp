// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker quote inputs as supplied by the quoting front ends.
struct EmeaBrokerQuoteInput {
    std::string quote_no{};
    std::string broker_ref{};
    std::string status_code{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string insured_name{};
    std::string country_code{};
};

/// EmeaBrokerQuoteRater extracts emea broker quote when the vessel changes flag.
class EmeaBrokerQuoteRater {
public:
    explicit EmeaBrokerQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerQuoteInput& in) const;
    double rateLevy(const EmeaBrokerQuoteInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerQuoteInput& in) const;
    double rateExcessByClass(const EmeaBrokerQuoteInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerQuoteInput& in) const;
    double rateLoadingForTerm(const EmeaBrokerQuoteInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
