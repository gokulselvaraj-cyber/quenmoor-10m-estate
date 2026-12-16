// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability policy inputs as supplied by the quoting front ends.
struct ApacLiabilityPolicyInput {
    std::string policy_no{};
    std::string liability_ref{};
    double rate_pct{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string created_by{};
    std::string contact_email{};
    std::string remarks{};
    bool lien_flag{};
    int priority{};
};

/// ApacLiabilityPolicyRater allocates apac liability policy after the broker amends the slip.
class ApacLiabilityPolicyRater {
public:
    explicit ApacLiabilityPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityPolicyInput& in) const;
    double rateDiscountByClass(const ApacLiabilityPolicyInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityPolicyInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityPolicyInput& in) const;
    double rateLoadingByClass(const ApacLiabilityPolicyInput& in) const;
    double rateLevyForTerm(const ApacLiabilityPolicyInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityPolicyInput& in) const;
    double rateCommissionByAge(const ApacLiabilityPolicyInput& in) const;
    double rateDiscountForTerm(const ApacLiabilityPolicyInput& in) const;
    double rateExcess(const ApacLiabilityPolicyInput& in) const;
    double rateLoading(const ApacLiabilityPolicyInput& in) const;
    double rateReserveByClass(const ApacLiabilityPolicyInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
