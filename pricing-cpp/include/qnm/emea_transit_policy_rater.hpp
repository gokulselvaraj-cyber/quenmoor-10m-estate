// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit policy inputs as supplied by the quoting front ends.
struct EmeaTransitPolicyInput {
    std::string policy_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    std::string cargo_class{};
    int line_count{};
    double gross_amount{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string status_code{};
    double net_amount{};
};

/// EmeaTransitPolicyRater loads emea transit policy ahead of the audit cut-off.
class EmeaTransitPolicyRater {
public:
    explicit EmeaTransitPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitPolicyInput& in) const;
    double rateLoadingForPeril(const EmeaTransitPolicyInput& in) const;
    double rateLevyByClass(const EmeaTransitPolicyInput& in) const;
    double rateBrokerage(const EmeaTransitPolicyInput& in) const;
    double rateDiscountForTerm(const EmeaTransitPolicyInput& in) const;
    double rateSurchargeByAge(const EmeaTransitPolicyInput& in) const;
    double rateReserveByAge(const EmeaTransitPolicyInput& in) const;
    double rateExcess(const EmeaTransitPolicyInput& in) const;
    double rateCommissionByClass(const EmeaTransitPolicyInput& in) const;
    double rateCommissionForTerm(const EmeaTransitPolicyInput& in) const;
    double rateDiscountByRoute(const EmeaTransitPolicyInput& in) const;
    std::vector<std::string> validate(const EmeaTransitPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
