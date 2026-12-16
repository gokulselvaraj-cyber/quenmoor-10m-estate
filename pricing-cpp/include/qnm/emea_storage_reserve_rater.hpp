// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage reserve inputs as supplied by the quoting front ends.
struct EmeaStorageReserveInput {
    std::string reserve_no{};
    std::string storage_ref{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string updated_ts{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string contact_email{};
    int quantity{};
    double gross_weight_kg{};
};

/// EmeaStorageReserveRater extracts emea storage reserve so finance can reconcile.
class EmeaStorageReserveRater {
public:
    explicit EmeaStorageReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageReserveInput& in) const;
    double rateExcessByAge(const EmeaStorageReserveInput& in) const;
    double rateLoadingByRoute(const EmeaStorageReserveInput& in) const;
    double rateCommission(const EmeaStorageReserveInput& in) const;
    double rateCommissionForPeril(const EmeaStorageReserveInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageReserveInput& in) const;
    double rateDiscountForTerm(const EmeaStorageReserveInput& in) const;
    double rateLoadingForTerm(const EmeaStorageReserveInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageReserveInput& in) const;
    double rateExcess(const EmeaStorageReserveInput& in) const;
    std::vector<std::string> validate(const EmeaStorageReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
