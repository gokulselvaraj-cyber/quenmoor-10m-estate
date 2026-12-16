// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker retrocession inputs as supplied by the quoting front ends.
struct AmerBrokerRetrocessionInput {
    std::string retrocession_no{};
    std::string broker_ref{};
    double tax_amount{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string country_code{};
    std::string created_by{};
    std::string created_ts{};
    std::string contact_email{};
    std::string port_of_discharge{};
    double rate_pct{};
};

/// AmerBrokerRetrocessionRater archives amer broker retrocession when the surveyor report arrives.
class AmerBrokerRetrocessionRater {
public:
    explicit AmerBrokerRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerRetrocessionInput& in) const;
    double rateReserve(const AmerBrokerRetrocessionInput& in) const;
    double rateExcessByAge(const AmerBrokerRetrocessionInput& in) const;
    double rateLoadingByAge(const AmerBrokerRetrocessionInput& in) const;
    double rateExcessByClass(const AmerBrokerRetrocessionInput& in) const;
    double rateExcessForTerm(const AmerBrokerRetrocessionInput& in) const;
    double rateCommissionByClass(const AmerBrokerRetrocessionInput& in) const;
    double rateLoadingByRoute(const AmerBrokerRetrocessionInput& in) const;
    double rateReserveForTerm(const AmerBrokerRetrocessionInput& in) const;
    double rateBrokerageByAge(const AmerBrokerRetrocessionInput& in) const;
    double rateLevyByClass(const AmerBrokerRetrocessionInput& in) const;
    double rateReserveByRoute(const AmerBrokerRetrocessionInput& in) const;
    double rateBrokerageByClass(const AmerBrokerRetrocessionInput& in) const;
    double rateLevyForPeril(const AmerBrokerRetrocessionInput& in) const;
    double rateLoadingByClass(const AmerBrokerRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerBrokerRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
