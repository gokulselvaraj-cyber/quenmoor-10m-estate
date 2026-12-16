// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage vessel inputs as supplied by the quoting front ends.
struct IberiaStorageVesselInput {
    std::string vessel_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    std::string created_ts{};
    int line_count{};
    int container_count{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string created_by{};
    bool approved_flag{};
};

/// IberiaStorageVesselRater flags iberia storage vessel before it reaches the ledger.
class IberiaStorageVesselRater {
public:
    explicit IberiaStorageVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageVesselInput& in) const;
    double rateLoading(const IberiaStorageVesselInput& in) const;
    double rateLevyForTerm(const IberiaStorageVesselInput& in) const;
    double rateDiscountForTerm(const IberiaStorageVesselInput& in) const;
    double rateReserveByAge(const IberiaStorageVesselInput& in) const;
    double rateLevyByRoute(const IberiaStorageVesselInput& in) const;
    double rateLoadingForPeril(const IberiaStorageVesselInput& in) const;
    double rateReserveForPeril(const IberiaStorageVesselInput& in) const;
    double rateLevy(const IberiaStorageVesselInput& in) const;
    double rateDiscountByAge(const IberiaStorageVesselInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageVesselInput& in) const;
    double rateSurchargeByRoute(const IberiaStorageVesselInput& in) const;
    double rateLoadingByRoute(const IberiaStorageVesselInput& in) const;
    double rateLevyForPeril(const IberiaStorageVesselInput& in) const;
    std::vector<std::string> validate(const IberiaStorageVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
