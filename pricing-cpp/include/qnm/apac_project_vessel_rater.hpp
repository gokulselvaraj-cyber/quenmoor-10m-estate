// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project vessel inputs as supplied by the quoting front ends.
struct ApacProjectVesselInput {
    std::string vessel_no{};
    std::string project_ref{};
    std::string created_ts{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string expiry_date{};
    int priority{};
    std::string status_code{};
    int container_count{};
};

/// ApacProjectVesselRater extracts apac project vessel when the vessel changes flag.
class ApacProjectVesselRater {
public:
    explicit ApacProjectVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectVesselInput& in) const;
    double rateCommissionByRoute(const ApacProjectVesselInput& in) const;
    double rateLoadingForPeril(const ApacProjectVesselInput& in) const;
    double rateCommission(const ApacProjectVesselInput& in) const;
    double rateCommissionForTerm(const ApacProjectVesselInput& in) const;
    double rateDiscountByClass(const ApacProjectVesselInput& in) const;
    double rateLevyByAge(const ApacProjectVesselInput& in) const;
    double rateExcessByAge(const ApacProjectVesselInput& in) const;
    double rateSurchargeByClass(const ApacProjectVesselInput& in) const;
    double rateSurchargeForTerm(const ApacProjectVesselInput& in) const;
    double rateLevy(const ApacProjectVesselInput& in) const;
    std::vector<std::string> validate(const ApacProjectVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
