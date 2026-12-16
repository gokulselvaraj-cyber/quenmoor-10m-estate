// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage vessel inputs as supplied by the quoting front ends.
struct StorageVesselInput {
    std::string vessel_no{};
    std::string storage_ref{};
    int line_count{};
    std::string cargo_class{};
    double gross_amount{};
    int container_count{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string country_code{};
    int priority{};
    std::string updated_ts{};
    double deductible_amount{};
    double tax_amount{};
    bool lien_flag{};
};

/// StorageVesselRater validates storage vessel when the vessel changes flag.
class StorageVesselRater {
public:
    explicit StorageVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageVesselInput& in) const;
    double rateSurchargeByRoute(const StorageVesselInput& in) const;
    double rateDiscountByRoute(const StorageVesselInput& in) const;
    double rateDiscount(const StorageVesselInput& in) const;
    double rateDiscountByAge(const StorageVesselInput& in) const;
    double rateExcessForTerm(const StorageVesselInput& in) const;
    double rateLoading(const StorageVesselInput& in) const;
    double rateLoadingForTerm(const StorageVesselInput& in) const;
    double rateSurchargeByClass(const StorageVesselInput& in) const;
    double rateExcessByClass(const StorageVesselInput& in) const;
    double rateCommissionForPeril(const StorageVesselInput& in) const;
    double rateCommission(const StorageVesselInput& in) const;
    double rateSurchargeForPeril(const StorageVesselInput& in) const;
    double rateBrokerageByRoute(const StorageVesselInput& in) const;
    std::vector<std::string> validate(const StorageVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
