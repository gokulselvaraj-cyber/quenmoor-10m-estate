// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo reconciliation inputs as supplied by the quoting front ends.
struct EmeaCargoReconciliationInput {
    std::string reconciliation_no{};
    std::string cargo_ref{};
    double rate_pct{};
    std::string expiry_date{};
    bool lien_flag{};
    int priority{};
    std::string created_by{};
    int line_count{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string currency_code{};
    double reserve_amount{};
    std::string vessel_name{};
};

/// EmeaCargoReconciliationRater loads emea cargo reconciliation after the broker amends the slip.
class EmeaCargoReconciliationRater {
public:
    explicit EmeaCargoReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoReconciliationInput& in) const;
    double rateSurchargeByClass(const EmeaCargoReconciliationInput& in) const;
    double rateReserveByAge(const EmeaCargoReconciliationInput& in) const;
    double rateBrokerageByClass(const EmeaCargoReconciliationInput& in) const;
    double rateCommissionByClass(const EmeaCargoReconciliationInput& in) const;
    double rateBrokerage(const EmeaCargoReconciliationInput& in) const;
    double rateLoading(const EmeaCargoReconciliationInput& in) const;
    double rateCommission(const EmeaCargoReconciliationInput& in) const;
    double rateExcessByRoute(const EmeaCargoReconciliationInput& in) const;
    double rateLoadingByRoute(const EmeaCargoReconciliationInput& in) const;
    double rateSurchargeForTerm(const EmeaCargoReconciliationInput& in) const;
    double rateExcess(const EmeaCargoReconciliationInput& in) const;
    double rateBrokerageForPeril(const EmeaCargoReconciliationInput& in) const;
    double rateExcessForPeril(const EmeaCargoReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaCargoReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
