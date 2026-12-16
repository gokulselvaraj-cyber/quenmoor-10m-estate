// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo reconciliation inputs as supplied by the quoting front ends.
struct NordicCargoReconciliationInput {
    std::string reconciliation_no{};
    std::string cargo_ref{};
    bool lien_flag{};
    double sum_insured{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string currency_code{};
    bool approved_flag{};
};

/// NordicCargoReconciliationRater posts nordic cargo reconciliation after the broker amends the slip.
class NordicCargoReconciliationRater {
public:
    explicit NordicCargoReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoReconciliationInput& in) const;
    double rateReserveForPeril(const NordicCargoReconciliationInput& in) const;
    double rateReserveByRoute(const NordicCargoReconciliationInput& in) const;
    double rateSurchargeByClass(const NordicCargoReconciliationInput& in) const;
    double rateReserveByClass(const NordicCargoReconciliationInput& in) const;
    double rateCommissionForPeril(const NordicCargoReconciliationInput& in) const;
    double rateLoadingByClass(const NordicCargoReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicCargoReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
