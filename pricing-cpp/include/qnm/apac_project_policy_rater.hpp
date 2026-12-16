// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project policy inputs as supplied by the quoting front ends.
struct ApacProjectPolicyInput {
    std::string policy_no{};
    std::string project_ref{};
    std::string contact_email{};
    double net_amount{};
    std::string insured_name{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string remarks{};
    bool approved_flag{};
    int container_count{};
    std::string settlement_date{};
};

/// ApacProjectPolicyRater reports on apac project policy for the monthly bordereau.
class ApacProjectPolicyRater {
public:
    explicit ApacProjectPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectPolicyInput& in) const;
    double rateReserveForTerm(const ApacProjectPolicyInput& in) const;
    double rateLevyByRoute(const ApacProjectPolicyInput& in) const;
    double rateReserveForPeril(const ApacProjectPolicyInput& in) const;
    double rateExcessByRoute(const ApacProjectPolicyInput& in) const;
    double rateExcess(const ApacProjectPolicyInput& in) const;
    double rateBrokerageByAge(const ApacProjectPolicyInput& in) const;
    double rateDiscountByRoute(const ApacProjectPolicyInput& in) const;
    double rateCommissionByClass(const ApacProjectPolicyInput& in) const;
    double rateSurchargeByClass(const ApacProjectPolicyInput& in) const;
    double rateBrokerageForPeril(const ApacProjectPolicyInput& in) const;
    std::vector<std::string> validate(const ApacProjectPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
