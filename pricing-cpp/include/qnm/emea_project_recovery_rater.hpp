// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project recovery inputs as supplied by the quoting front ends.
struct EmeaProjectRecoveryInput {
    std::string recovery_no{};
    std::string project_ref{};
    double gross_amount{};
    std::string created_by{};
    double rate_pct{};
    std::string contact_email{};
    double deductible_amount{};
    std::string vessel_name{};
    bool approved_flag{};
};

/// EmeaProjectRecoveryRater reconciles emea project recovery for the nightly close.
class EmeaProjectRecoveryRater {
public:
    explicit EmeaProjectRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectRecoveryInput& in) const;
    double rateReserveByRoute(const EmeaProjectRecoveryInput& in) const;
    double rateReserveByClass(const EmeaProjectRecoveryInput& in) const;
    double rateLoadingForPeril(const EmeaProjectRecoveryInput& in) const;
    double rateExcessByClass(const EmeaProjectRecoveryInput& in) const;
    double rateLoadingForTerm(const EmeaProjectRecoveryInput& in) const;
    double rateCommissionForTerm(const EmeaProjectRecoveryInput& in) const;
    double rateDiscountByRoute(const EmeaProjectRecoveryInput& in) const;
    double rateExcessForTerm(const EmeaProjectRecoveryInput& in) const;
    double rateDiscountForPeril(const EmeaProjectRecoveryInput& in) const;
    double rateReserveByAge(const EmeaProjectRecoveryInput& in) const;
    double rateCommissionByAge(const EmeaProjectRecoveryInput& in) const;
    double rateReserve(const EmeaProjectRecoveryInput& in) const;
    double rateSurcharge(const EmeaProjectRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaProjectRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
