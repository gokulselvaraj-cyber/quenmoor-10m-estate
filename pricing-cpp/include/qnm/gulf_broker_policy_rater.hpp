// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker policy inputs as supplied by the quoting front ends.
struct GulfBrokerPolicyInput {
    std::string policy_no{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string status_code{};
    std::string created_by{};
    double gross_amount{};
    std::string country_code{};
    std::string currency_code{};
    int container_count{};
    double gross_weight_kg{};
    double tax_amount{};
    bool cancelled_flag{};
};

/// GulfBrokerPolicyRater re-rates gulf broker policy before it reaches the ledger.
class GulfBrokerPolicyRater {
public:
    explicit GulfBrokerPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerPolicyInput& in) const;
    double rateDiscount(const GulfBrokerPolicyInput& in) const;
    double rateCommissionByClass(const GulfBrokerPolicyInput& in) const;
    double rateCommission(const GulfBrokerPolicyInput& in) const;
    double rateLevy(const GulfBrokerPolicyInput& in) const;
    double rateBrokerageForPeril(const GulfBrokerPolicyInput& in) const;
    double rateLoadingForPeril(const GulfBrokerPolicyInput& in) const;
    double rateLevyByAge(const GulfBrokerPolicyInput& in) const;
    double rateBrokerageForTerm(const GulfBrokerPolicyInput& in) const;
    double rateExcessForPeril(const GulfBrokerPolicyInput& in) const;
    double rateSurchargeByRoute(const GulfBrokerPolicyInput& in) const;
    double rateLoadingByAge(const GulfBrokerPolicyInput& in) const;
    double rateDiscountByAge(const GulfBrokerPolicyInput& in) const;
    double rateCommissionForTerm(const GulfBrokerPolicyInput& in) const;
    double rateBrokerageByClass(const GulfBrokerPolicyInput& in) const;
    std::vector<std::string> validate(const GulfBrokerPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
