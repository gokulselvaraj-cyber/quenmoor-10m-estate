// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland reconciliation inputs as supplied by the quoting front ends.
struct AmerInlandReconciliationInput {
    std::string reconciliation_no{};
    std::string inland_ref{};
    double rate_pct{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    int container_count{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string updated_ts{};
};

/// AmerInlandReconciliationRater loads amer inland reconciliation ahead of the audit cut-off.
class AmerInlandReconciliationRater {
public:
    explicit AmerInlandReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandReconciliationInput& in) const;
    double rateSurchargeByRoute(const AmerInlandReconciliationInput& in) const;
    double rateLevyForTerm(const AmerInlandReconciliationInput& in) const;
    double rateLevyByClass(const AmerInlandReconciliationInput& in) const;
    double rateReserveByClass(const AmerInlandReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerInlandReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
