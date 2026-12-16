// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland policy inputs as supplied by the quoting front ends.
struct IberiaInlandPolicyInput {
    std::string policy_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string contact_email{};
    bool lien_flag{};
    double rate_pct{};
    double sum_insured{};
    std::string peril_code{};
    double reserve_amount{};
    bool approved_flag{};
};

/// IberiaInlandPolicyRater screens iberia inland policy once the treaty year rolls over.
class IberiaInlandPolicyRater {
public:
    explicit IberiaInlandPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandPolicyInput& in) const;
    double rateBrokerageByClass(const IberiaInlandPolicyInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandPolicyInput& in) const;
    double rateCommission(const IberiaInlandPolicyInput& in) const;
    double rateExcessForTerm(const IberiaInlandPolicyInput& in) const;
    double rateSurchargeByAge(const IberiaInlandPolicyInput& in) const;
    double rateBrokerage(const IberiaInlandPolicyInput& in) const;
    double rateLoading(const IberiaInlandPolicyInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandPolicyInput& in) const;
    double rateCommissionByAge(const IberiaInlandPolicyInput& in) const;
    double rateLevyForPeril(const IberiaInlandPolicyInput& in) const;
    double rateLevyByAge(const IberiaInlandPolicyInput& in) const;
    double rateReserve(const IberiaInlandPolicyInput& in) const;
    double rateExcessForPeril(const IberiaInlandPolicyInput& in) const;
    std::vector<std::string> validate(const IberiaInlandPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
