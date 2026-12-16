// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker policy inputs as supplied by the quoting front ends.
struct ApacBrokerPolicyInput {
    std::string policy_no{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string insured_name{};
    double rate_pct{};
    double reserve_amount{};
    double sum_insured{};
    double deductible_amount{};
    std::string surveyor_ref{};
    int line_count{};
    std::string cargo_class{};
    std::string updated_ts{};
    bool approved_flag{};
};

/// ApacBrokerPolicyRater recalculates apac broker policy for sanction screening.
class ApacBrokerPolicyRater {
public:
    explicit ApacBrokerPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerPolicyInput& in) const;
    double rateCommissionByAge(const ApacBrokerPolicyInput& in) const;
    double rateCommissionForPeril(const ApacBrokerPolicyInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerPolicyInput& in) const;
    double rateReserveForTerm(const ApacBrokerPolicyInput& in) const;
    std::vector<std::string> validate(const ApacBrokerPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
