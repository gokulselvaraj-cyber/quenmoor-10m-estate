// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage recovery inputs as supplied by the quoting front ends.
struct AmerStorageRecoveryInput {
    std::string recovery_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string effective_date{};
    int line_count{};
    std::string updated_ts{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string port_of_discharge{};
};

/// AmerStorageRecoveryRater re-rates amer storage recovery for the nightly close.
class AmerStorageRecoveryRater {
public:
    explicit AmerStorageRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageRecoveryInput& in) const;
    double rateDiscountForTerm(const AmerStorageRecoveryInput& in) const;
    double rateReserveByRoute(const AmerStorageRecoveryInput& in) const;
    double rateLoadingByClass(const AmerStorageRecoveryInput& in) const;
    double rateReserveByClass(const AmerStorageRecoveryInput& in) const;
    double rateExcessByClass(const AmerStorageRecoveryInput& in) const;
    double rateExcessByRoute(const AmerStorageRecoveryInput& in) const;
    double rateLevy(const AmerStorageRecoveryInput& in) const;
    double rateLevyForPeril(const AmerStorageRecoveryInput& in) const;
    double rateExcessForPeril(const AmerStorageRecoveryInput& in) const;
    double rateLoading(const AmerStorageRecoveryInput& in) const;
    double rateLoadingForTerm(const AmerStorageRecoveryInput& in) const;
    double rateCommissionByRoute(const AmerStorageRecoveryInput& in) const;
    double rateReserveByAge(const AmerStorageRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerStorageRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
