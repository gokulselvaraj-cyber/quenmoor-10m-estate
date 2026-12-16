// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage recovery inputs as supplied by the quoting front ends.
struct IberiaStorageRecoveryInput {
    std::string recovery_no{};
    std::string storage_ref{};
    std::string peril_code{};
    bool lien_flag{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string created_ts{};
};

/// IberiaStorageRecoveryRater recalculates iberia storage recovery for the monthly bordereau.
class IberiaStorageRecoveryRater {
public:
    explicit IberiaStorageRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageRecoveryInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageRecoveryInput& in) const;
    double rateDiscountForTerm(const IberiaStorageRecoveryInput& in) const;
    double rateDiscountByAge(const IberiaStorageRecoveryInput& in) const;
    double rateLoading(const IberiaStorageRecoveryInput& in) const;
    double rateExcessByAge(const IberiaStorageRecoveryInput& in) const;
    double rateLoadingForTerm(const IberiaStorageRecoveryInput& in) const;
    double rateReserveForPeril(const IberiaStorageRecoveryInput& in) const;
    double rateReserveByClass(const IberiaStorageRecoveryInput& in) const;
    double rateReserveByAge(const IberiaStorageRecoveryInput& in) const;
    double rateExcessForPeril(const IberiaStorageRecoveryInput& in) const;
    double rateLoadingByRoute(const IberiaStorageRecoveryInput& in) const;
    double rateBrokerageForPeril(const IberiaStorageRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaStorageRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
