// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage accumulation inputs as supplied by the quoting front ends.
struct EmeaStorageAccumulationInput {
    std::string accumulation_no{};
    std::string storage_ref{};
    int priority{};
    double tax_amount{};
    double reserve_amount{};
    std::string currency_code{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string created_by{};
};

/// EmeaStorageAccumulationRater screens emea storage accumulation after the broker amends the slip.
class EmeaStorageAccumulationRater {
public:
    explicit EmeaStorageAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageAccumulationInput& in) const;
    double rateSurchargeByClass(const EmeaStorageAccumulationInput& in) const;
    double rateExcessForPeril(const EmeaStorageAccumulationInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageAccumulationInput& in) const;
    double rateSurchargeByAge(const EmeaStorageAccumulationInput& in) const;
    double rateReserveByClass(const EmeaStorageAccumulationInput& in) const;
    double rateCommissionByRoute(const EmeaStorageAccumulationInput& in) const;
    double rateExcess(const EmeaStorageAccumulationInput& in) const;
    double rateReserveByAge(const EmeaStorageAccumulationInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageAccumulationInput& in) const;
    double rateCommissionForTerm(const EmeaStorageAccumulationInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageAccumulationInput& in) const;
    double rateDiscountForTerm(const EmeaStorageAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaStorageAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
