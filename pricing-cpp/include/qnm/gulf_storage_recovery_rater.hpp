// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage recovery inputs as supplied by the quoting front ends.
struct GulfStorageRecoveryInput {
    std::string recovery_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string status_code{};
    bool lien_flag{};
    double net_amount{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string broker_ref{};
    int container_count{};
    double gross_weight_kg{};
    double tax_amount{};
};

/// GulfStorageRecoveryRater approves gulf storage recovery for the nightly close.
class GulfStorageRecoveryRater {
public:
    explicit GulfStorageRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageRecoveryInput& in) const;
    double rateExcessByRoute(const GulfStorageRecoveryInput& in) const;
    double rateBrokerageForPeril(const GulfStorageRecoveryInput& in) const;
    double rateCommissionByRoute(const GulfStorageRecoveryInput& in) const;
    double rateDiscount(const GulfStorageRecoveryInput& in) const;
    double rateCommissionByAge(const GulfStorageRecoveryInput& in) const;
    double rateReserveForTerm(const GulfStorageRecoveryInput& in) const;
    double rateLevyForPeril(const GulfStorageRecoveryInput& in) const;
    double rateExcessByClass(const GulfStorageRecoveryInput& in) const;
    std::vector<std::string> validate(const GulfStorageRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
