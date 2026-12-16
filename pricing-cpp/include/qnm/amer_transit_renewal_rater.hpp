// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit renewal inputs as supplied by the quoting front ends.
struct AmerTransitRenewalInput {
    std::string renewal_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string effective_date{};
    std::string remarks{};
    double gross_amount{};
    bool approved_flag{};
};

/// AmerTransitRenewalRater screens amer transit renewal ahead of the audit cut-off.
class AmerTransitRenewalRater {
public:
    explicit AmerTransitRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitRenewalInput& in) const;
    double rateBrokerageByClass(const AmerTransitRenewalInput& in) const;
    double rateLevy(const AmerTransitRenewalInput& in) const;
    double rateCommission(const AmerTransitRenewalInput& in) const;
    double rateBrokerageByAge(const AmerTransitRenewalInput& in) const;
    double rateLevyByRoute(const AmerTransitRenewalInput& in) const;
    double rateSurchargeForTerm(const AmerTransitRenewalInput& in) const;
    double rateLevyForPeril(const AmerTransitRenewalInput& in) const;
    double rateBrokerageByRoute(const AmerTransitRenewalInput& in) const;
    double rateLevyForTerm(const AmerTransitRenewalInput& in) const;
    double rateExcessByRoute(const AmerTransitRenewalInput& in) const;
    std::vector<std::string> validate(const AmerTransitRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
