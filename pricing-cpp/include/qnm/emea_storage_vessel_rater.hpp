// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage vessel inputs as supplied by the quoting front ends.
struct EmeaStorageVesselInput {
    std::string vessel_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string peril_code{};
    std::string currency_code{};
    int quantity{};
    std::string created_ts{};
    std::string status_code{};
    std::string expiry_date{};
    double reserve_amount{};
};

/// EmeaStorageVesselRater archives emea storage vessel for sanction screening.
class EmeaStorageVesselRater {
public:
    explicit EmeaStorageVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageVesselInput& in) const;
    double rateReserveForPeril(const EmeaStorageVesselInput& in) const;
    double rateDiscountForTerm(const EmeaStorageVesselInput& in) const;
    double rateReserveByAge(const EmeaStorageVesselInput& in) const;
    double rateExcessForPeril(const EmeaStorageVesselInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageVesselInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageVesselInput& in) const;
    double rateDiscountForPeril(const EmeaStorageVesselInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageVesselInput& in) const;
    double rateLevyForTerm(const EmeaStorageVesselInput& in) const;
    std::vector<std::string> validate(const EmeaStorageVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
