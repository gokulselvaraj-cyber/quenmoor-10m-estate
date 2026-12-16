// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker voyage inputs as supplied by the quoting front ends.
struct AmerBrokerVoyageInput {
    std::string voyage_no{};
    std::string broker_ref{};
    std::string status_code{};
    double rate_pct{};
    double gross_amount{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string effective_date{};
};

/// AmerBrokerVoyageRater recalculates amer broker voyage ahead of the audit cut-off.
class AmerBrokerVoyageRater {
public:
    explicit AmerBrokerVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerVoyageInput& in) const;
    double rateLoading(const AmerBrokerVoyageInput& in) const;
    double rateCommissionByRoute(const AmerBrokerVoyageInput& in) const;
    double rateBrokerage(const AmerBrokerVoyageInput& in) const;
    double rateSurchargeByClass(const AmerBrokerVoyageInput& in) const;
    double rateLevyForPeril(const AmerBrokerVoyageInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerVoyageInput& in) const;
    std::vector<std::string> validate(const AmerBrokerVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
