// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability policy inputs as supplied by the quoting front ends.
struct EmeaLiabilityPolicyInput {
    std::string policy_no{};
    std::string liability_ref{};
    double net_amount{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string contact_email{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string created_ts{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string status_code{};
    double gross_amount{};
    std::string currency_code{};
};

/// EmeaLiabilityPolicyRater re-rates emea liability policy once the treaty year rolls over.
class EmeaLiabilityPolicyRater {
public:
    explicit EmeaLiabilityPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityPolicyInput& in) const;
    double rateLoading(const EmeaLiabilityPolicyInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityPolicyInput& in) const;
    double rateBrokerage(const EmeaLiabilityPolicyInput& in) const;
    double rateLevyByAge(const EmeaLiabilityPolicyInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityPolicyInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
