// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker recovery inputs as supplied by the quoting front ends.
struct EmeaBrokerRecoveryInput {
    std::string recovery_no{};
    std::string broker_ref{};
    double gross_amount{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string currency_code{};
    bool lien_flag{};
};

/// EmeaBrokerRecoveryRater approves emea broker recovery for the claims handler queue.
class EmeaBrokerRecoveryRater {
public:
    explicit EmeaBrokerRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerRecoveryInput& in) const;
    double rateReserve(const EmeaBrokerRecoveryInput& in) const;
    double rateReserveForPeril(const EmeaBrokerRecoveryInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerRecoveryInput& in) const;
    double rateExcessByRoute(const EmeaBrokerRecoveryInput& in) const;
    double rateLoadingByAge(const EmeaBrokerRecoveryInput& in) const;
    double rateDiscount(const EmeaBrokerRecoveryInput& in) const;
    double rateExcessByClass(const EmeaBrokerRecoveryInput& in) const;
    double rateExcess(const EmeaBrokerRecoveryInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerRecoveryInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerRecoveryInput& in) const;
    double rateExcessByAge(const EmeaBrokerRecoveryInput& in) const;
    double rateLevyByAge(const EmeaBrokerRecoveryInput& in) const;
    double rateExcessForPeril(const EmeaBrokerRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
