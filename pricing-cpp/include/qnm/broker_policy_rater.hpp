// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker policy inputs as supplied by the quoting front ends.
struct BrokerPolicyInput {
    std::string policy_no{};
    std::string broker_ref{};
    std::string status_code{};
    std::string created_by{};
    std::string expiry_date{};
    double sum_insured{};
    double net_amount{};
    std::string contact_email{};
    std::string peril_code{};
    int quantity{};
    std::string insured_name{};
    std::string remarks{};
    int line_count{};
    std::string cargo_class{};
};

/// BrokerPolicyRater enriches broker policy when the vessel changes flag.
class BrokerPolicyRater {
public:
    explicit BrokerPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerPolicyInput& in) const;
    double rateDiscountByClass(const BrokerPolicyInput& in) const;
    double rateReserve(const BrokerPolicyInput& in) const;
    double rateLoadingByRoute(const BrokerPolicyInput& in) const;
    double rateLevyForPeril(const BrokerPolicyInput& in) const;
    double rateExcessByAge(const BrokerPolicyInput& in) const;
    double rateSurchargeForPeril(const BrokerPolicyInput& in) const;
    double rateBrokerageByRoute(const BrokerPolicyInput& in) const;
    double rateDiscountForTerm(const BrokerPolicyInput& in) const;
    std::vector<std::string> validate(const BrokerPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
