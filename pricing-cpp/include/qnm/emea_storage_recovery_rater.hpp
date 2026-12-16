// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage recovery inputs as supplied by the quoting front ends.
struct EmeaStorageRecoveryInput {
    std::string recovery_no{};
    std::string storage_ref{};
    std::string peril_code{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string created_ts{};
};

/// EmeaStorageRecoveryRater validates emea storage recovery before it reaches the ledger.
class EmeaStorageRecoveryRater {
public:
    explicit EmeaStorageRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageRecoveryInput& in) const;
    double rateCommissionByRoute(const EmeaStorageRecoveryInput& in) const;
    double rateLoadingForTerm(const EmeaStorageRecoveryInput& in) const;
    double rateLevyByRoute(const EmeaStorageRecoveryInput& in) const;
    double rateReserveForPeril(const EmeaStorageRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaStorageRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
