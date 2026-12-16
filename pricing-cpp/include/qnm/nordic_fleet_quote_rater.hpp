// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet quote inputs as supplied by the quoting front ends.
struct NordicFleetQuoteInput {
    std::string quote_no{};
    std::string fleet_ref{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string broker_ref{};
    double net_amount{};
    double gross_amount{};
    std::string country_code{};
};

/// NordicFleetQuoteRater reports on nordic fleet quote for the claims handler queue.
class NordicFleetQuoteRater {
public:
    explicit NordicFleetQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetQuoteInput& in) const;
    double rateSurchargeForTerm(const NordicFleetQuoteInput& in) const;
    double rateCommissionForTerm(const NordicFleetQuoteInput& in) const;
    double rateBrokerageByRoute(const NordicFleetQuoteInput& in) const;
    double rateReserveByClass(const NordicFleetQuoteInput& in) const;
    double rateSurchargeByAge(const NordicFleetQuoteInput& in) const;
    double rateLoadingForTerm(const NordicFleetQuoteInput& in) const;
    std::vector<std::string> validate(const NordicFleetQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
