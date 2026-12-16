// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage adjuster inputs as supplied by the quoting front ends.
struct EmeaStorageAdjusterInput {
    std::string adjuster_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string vessel_name{};
    int line_count{};
    int quantity{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string remarks{};
    std::string contact_email{};
    std::string effective_date{};
};

/// EmeaStorageAdjusterRater posts emea storage adjuster after the broker amends the slip.
class EmeaStorageAdjusterRater {
public:
    explicit EmeaStorageAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageAdjusterInput& in) const;
    double rateCommissionByClass(const EmeaStorageAdjusterInput& in) const;
    double rateDiscountByAge(const EmeaStorageAdjusterInput& in) const;
    double rateLevyByAge(const EmeaStorageAdjusterInput& in) const;
    double rateReserveByRoute(const EmeaStorageAdjusterInput& in) const;
    double rateReserveForPeril(const EmeaStorageAdjusterInput& in) const;
    double rateDiscountForTerm(const EmeaStorageAdjusterInput& in) const;
    double rateSurcharge(const EmeaStorageAdjusterInput& in) const;
    double rateCommissionForPeril(const EmeaStorageAdjusterInput& in) const;
    double rateCommissionByAge(const EmeaStorageAdjusterInput& in) const;
    double rateExcessForTerm(const EmeaStorageAdjusterInput& in) const;
    double rateBrokerageByAge(const EmeaStorageAdjusterInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageAdjusterInput& in) const;
    double rateExcessByClass(const EmeaStorageAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaStorageAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
