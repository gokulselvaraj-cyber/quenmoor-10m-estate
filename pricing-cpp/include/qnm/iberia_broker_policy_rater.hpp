// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker policy inputs as supplied by the quoting front ends.
struct IberiaBrokerPolicyInput {
    std::string policy_no{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string created_ts{};
    std::string status_code{};
    double gross_amount{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    int quantity{};
};

/// IberiaBrokerPolicyRater flags iberia broker policy when the surveyor report arrives.
class IberiaBrokerPolicyRater {
public:
    explicit IberiaBrokerPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerPolicyInput& in) const;
    double rateExcess(const IberiaBrokerPolicyInput& in) const;
    double rateLevyByRoute(const IberiaBrokerPolicyInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerPolicyInput& in) const;
    double rateBrokerageForPeril(const IberiaBrokerPolicyInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerPolicyInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerPolicyInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerPolicyInput& in) const;
    double rateBrokerageByClass(const IberiaBrokerPolicyInput& in) const;
    double rateExcessForPeril(const IberiaBrokerPolicyInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerPolicyInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
