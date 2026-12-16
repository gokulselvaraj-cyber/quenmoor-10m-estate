// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker adjuster inputs as supplied by the quoting front ends.
struct AmerBrokerAdjusterInput {
    std::string adjuster_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string created_by{};
    std::string insured_name{};
    std::string currency_code{};
    std::string country_code{};
    bool lien_flag{};
    std::string status_code{};
    std::string remarks{};
    std::string peril_code{};
    std::string port_of_discharge{};
    int line_count{};
    double reserve_amount{};
};

/// AmerBrokerAdjusterRater extracts amer broker adjuster for the nightly close.
class AmerBrokerAdjusterRater {
public:
    explicit AmerBrokerAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerAdjusterInput& in) const;
    double rateBrokerageByAge(const AmerBrokerAdjusterInput& in) const;
    double rateLoadingByClass(const AmerBrokerAdjusterInput& in) const;
    double rateSurchargeByClass(const AmerBrokerAdjusterInput& in) const;
    double rateReserve(const AmerBrokerAdjusterInput& in) const;
    double rateExcessByClass(const AmerBrokerAdjusterInput& in) const;
    double rateDiscountByRoute(const AmerBrokerAdjusterInput& in) const;
    double rateCommissionByAge(const AmerBrokerAdjusterInput& in) const;
    double rateDiscountByClass(const AmerBrokerAdjusterInput& in) const;
    double rateBrokerageByClass(const AmerBrokerAdjusterInput& in) const;
    double rateLoadingByAge(const AmerBrokerAdjusterInput& in) const;
    double rateReserveForTerm(const AmerBrokerAdjusterInput& in) const;
    double rateLoadingForTerm(const AmerBrokerAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerBrokerAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
