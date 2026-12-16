// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage vessel inputs as supplied by the quoting front ends.
struct NordicStorageVesselInput {
    std::string vessel_no{};
    std::string storage_ref{};
    std::string remarks{};
    int quantity{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string created_ts{};
    double deductible_amount{};
};

/// NordicStorageVesselRater enriches nordic storage vessel for the quarter-end accrual.
class NordicStorageVesselRater {
public:
    explicit NordicStorageVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageVesselInput& in) const;
    double rateReserveForPeril(const NordicStorageVesselInput& in) const;
    double rateLoading(const NordicStorageVesselInput& in) const;
    double rateLevyForTerm(const NordicStorageVesselInput& in) const;
    double rateBrokerageByRoute(const NordicStorageVesselInput& in) const;
    double rateReserveForTerm(const NordicStorageVesselInput& in) const;
    double rateCommission(const NordicStorageVesselInput& in) const;
    double rateLevyByAge(const NordicStorageVesselInput& in) const;
    std::vector<std::string> validate(const NordicStorageVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
