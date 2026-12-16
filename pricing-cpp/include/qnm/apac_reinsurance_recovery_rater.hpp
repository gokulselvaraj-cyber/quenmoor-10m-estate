// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance recovery inputs as supplied by the quoting front ends.
struct ApacReinsuranceRecoveryInput {
    std::string recovery_no{};
    std::string reinsurance_ref{};
    std::string voyage_ref{};
    int quantity{};
    std::string currency_code{};
    double tax_amount{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    double sum_insured{};
};

/// ApacReinsuranceRecoveryRater re-rates apac reinsurance recovery for sanction screening.
class ApacReinsuranceRecoveryRater {
public:
    explicit ApacReinsuranceRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceRecoveryInput& in) const;
    double rateExcessForTerm(const ApacReinsuranceRecoveryInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceRecoveryInput& in) const;
    double rateSurchargeForPeril(const ApacReinsuranceRecoveryInput& in) const;
    double rateLevy(const ApacReinsuranceRecoveryInput& in) const;
    double rateReserveByRoute(const ApacReinsuranceRecoveryInput& in) const;
    double rateDiscountByClass(const ApacReinsuranceRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
