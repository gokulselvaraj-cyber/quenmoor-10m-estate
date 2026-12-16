// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project policy inputs as supplied by the quoting front ends.
struct IberiaProjectPolicyInput {
    std::string policy_no{};
    std::string project_ref{};
    bool approved_flag{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string insured_name{};
    double tax_amount{};
    int quantity{};
    int container_count{};
};

/// IberiaProjectPolicyRater reverses iberia project policy once the treaty year rolls over.
class IberiaProjectPolicyRater {
public:
    explicit IberiaProjectPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectPolicyInput& in) const;
    double rateCommissionForTerm(const IberiaProjectPolicyInput& in) const;
    double rateCommission(const IberiaProjectPolicyInput& in) const;
    double rateDiscountByRoute(const IberiaProjectPolicyInput& in) const;
    double rateReserveByRoute(const IberiaProjectPolicyInput& in) const;
    double rateExcessForTerm(const IberiaProjectPolicyInput& in) const;
    double rateBrokerageByRoute(const IberiaProjectPolicyInput& in) const;
    double rateSurchargeByClass(const IberiaProjectPolicyInput& in) const;
    std::vector<std::string> validate(const IberiaProjectPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
