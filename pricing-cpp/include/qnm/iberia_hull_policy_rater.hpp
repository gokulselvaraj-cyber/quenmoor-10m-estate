// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull policy inputs as supplied by the quoting front ends.
struct IberiaHullPolicyInput {
    std::string policy_no{};
    std::string hull_ref{};
    int priority{};
    bool approved_flag{};
    int container_count{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string status_code{};
    std::string currency_code{};
    std::string remarks{};
    std::string effective_date{};
    double tax_amount{};
};

/// IberiaHullPolicyRater approves iberia hull policy when the surveyor report arrives.
class IberiaHullPolicyRater {
public:
    explicit IberiaHullPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullPolicyInput& in) const;
    double rateLoadingByRoute(const IberiaHullPolicyInput& in) const;
    double rateCommissionForPeril(const IberiaHullPolicyInput& in) const;
    double rateExcessByRoute(const IberiaHullPolicyInput& in) const;
    double rateLevyByClass(const IberiaHullPolicyInput& in) const;
    double rateExcessForPeril(const IberiaHullPolicyInput& in) const;
    double rateExcess(const IberiaHullPolicyInput& in) const;
    double rateReserveByAge(const IberiaHullPolicyInput& in) const;
    double rateExcessForTerm(const IberiaHullPolicyInput& in) const;
    double rateCommission(const IberiaHullPolicyInput& in) const;
    double rateLevyByRoute(const IberiaHullPolicyInput& in) const;
    std::vector<std::string> validate(const IberiaHullPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
