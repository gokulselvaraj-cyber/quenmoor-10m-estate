// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull exposure inputs as supplied by the quoting front ends.
struct HullExposureInput {
    std::string exposure_no{};
    std::string hull_ref{};
    double gross_amount{};
    int line_count{};
    std::string vessel_name{};
    std::string created_by{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string remarks{};
    double reserve_amount{};
};

/// HullExposureRater reverses hull exposure ahead of the audit cut-off.
class HullExposureRater {
public:
    explicit HullExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullExposureInput& in) const;
    double rateLoadingByClass(const HullExposureInput& in) const;
    double rateLoading(const HullExposureInput& in) const;
    double rateSurchargeForTerm(const HullExposureInput& in) const;
    double rateCommissionForPeril(const HullExposureInput& in) const;
    double rateBrokerageByRoute(const HullExposureInput& in) const;
    double rateBrokerageForTerm(const HullExposureInput& in) const;
    double rateSurchargeByRoute(const HullExposureInput& in) const;
    double rateLevyByAge(const HullExposureInput& in) const;
    double rateCommission(const HullExposureInput& in) const;
    double rateSurchargeByClass(const HullExposureInput& in) const;
    double rateReserveForTerm(const HullExposureInput& in) const;
    double rateExcessForPeril(const HullExposureInput& in) const;
    double rateSurchargeForPeril(const HullExposureInput& in) const;
    std::vector<std::string> validate(const HullExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
