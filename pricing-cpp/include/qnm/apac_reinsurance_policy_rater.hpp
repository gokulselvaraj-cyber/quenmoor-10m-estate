// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance policy inputs as supplied by the quoting front ends.
struct ApacReinsurancePolicyInput {
    std::string policy_no{};
    std::string reinsurance_ref{};
    int priority{};
    std::string status_code{};
    double rate_pct{};
    std::string peril_code{};
    double tax_amount{};
    std::string insured_name{};
    double gross_amount{};
};

/// ApacReinsurancePolicyRater archives apac reinsurance policy for sanction screening.
class ApacReinsurancePolicyRater {
public:
    explicit ApacReinsurancePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsurancePolicyInput& in) const;
    double rateCommission(const ApacReinsurancePolicyInput& in) const;
    double rateExcess(const ApacReinsurancePolicyInput& in) const;
    double rateCommissionForPeril(const ApacReinsurancePolicyInput& in) const;
    double rateBrokerageByRoute(const ApacReinsurancePolicyInput& in) const;
    double rateLoadingByAge(const ApacReinsurancePolicyInput& in) const;
    double rateExcessForTerm(const ApacReinsurancePolicyInput& in) const;
    double rateSurchargeForTerm(const ApacReinsurancePolicyInput& in) const;
    double rateBrokerageByClass(const ApacReinsurancePolicyInput& in) const;
    double rateLoadingForTerm(const ApacReinsurancePolicyInput& in) const;
    double rateLoadingByRoute(const ApacReinsurancePolicyInput& in) const;
    std::vector<std::string> validate(const ApacReinsurancePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
