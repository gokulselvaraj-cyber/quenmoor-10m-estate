// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage vessel inputs as supplied by the quoting front ends.
struct ApacStorageVesselInput {
    std::string vessel_no{};
    std::string storage_ref{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string peril_code{};
    double gross_weight_kg{};
    int line_count{};
    double net_amount{};
    bool approved_flag{};
    bool lien_flag{};
};

/// ApacStorageVesselRater enriches apac storage vessel for sanction screening.
class ApacStorageVesselRater {
public:
    explicit ApacStorageVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageVesselInput& in) const;
    double rateSurchargeByRoute(const ApacStorageVesselInput& in) const;
    double rateLoadingByClass(const ApacStorageVesselInput& in) const;
    double rateDiscount(const ApacStorageVesselInput& in) const;
    double rateLoadingByAge(const ApacStorageVesselInput& in) const;
    double rateLoadingByRoute(const ApacStorageVesselInput& in) const;
    double rateLevyByRoute(const ApacStorageVesselInput& in) const;
    double rateCommissionByRoute(const ApacStorageVesselInput& in) const;
    std::vector<std::string> validate(const ApacStorageVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
