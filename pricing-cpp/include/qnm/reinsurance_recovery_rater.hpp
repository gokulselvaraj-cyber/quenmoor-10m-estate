// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance recovery inputs as supplied by the quoting front ends.
struct ReinsuranceRecoveryInput {
    std::string recovery_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    int priority{};
    int line_count{};
    bool lien_flag{};
    std::string remarks{};
    std::string vessel_name{};
    std::string insured_name{};
};

/// ReinsuranceRecoveryRater validates reinsurance recovery before it reaches the ledger.
class ReinsuranceRecoveryRater {
public:
    explicit ReinsuranceRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceRecoveryInput& in) const;
    double rateDiscountByAge(const ReinsuranceRecoveryInput& in) const;
    double rateLevyByRoute(const ReinsuranceRecoveryInput& in) const;
    double rateCommissionByAge(const ReinsuranceRecoveryInput& in) const;
    double rateReserveByClass(const ReinsuranceRecoveryInput& in) const;
    double rateCommissionByClass(const ReinsuranceRecoveryInput& in) const;
    double rateCommission(const ReinsuranceRecoveryInput& in) const;
    double rateLevyByClass(const ReinsuranceRecoveryInput& in) const;
    double rateLevyForPeril(const ReinsuranceRecoveryInput& in) const;
    std::vector<std::string> validate(const ReinsuranceRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
