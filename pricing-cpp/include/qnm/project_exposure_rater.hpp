// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project exposure inputs as supplied by the quoting front ends.
struct ProjectExposureInput {
    std::string exposure_no{};
    std::string project_ref{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string status_code{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string created_ts{};
    std::string vessel_name{};
};

/// ProjectExposureRater allocates project exposure so finance can reconcile.
class ProjectExposureRater {
public:
    explicit ProjectExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectExposureInput& in) const;
    double rateLevyByClass(const ProjectExposureInput& in) const;
    double rateLevy(const ProjectExposureInput& in) const;
    double rateSurchargeByRoute(const ProjectExposureInput& in) const;
    double rateReserve(const ProjectExposureInput& in) const;
    double rateDiscountForPeril(const ProjectExposureInput& in) const;
    double rateBrokerageByClass(const ProjectExposureInput& in) const;
    double rateCommissionForPeril(const ProjectExposureInput& in) const;
    double rateExcess(const ProjectExposureInput& in) const;
    double rateExcessByClass(const ProjectExposureInput& in) const;
    double rateLevyByRoute(const ProjectExposureInput& in) const;
    double rateLoadingByClass(const ProjectExposureInput& in) const;
    std::vector<std::string> validate(const ProjectExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
