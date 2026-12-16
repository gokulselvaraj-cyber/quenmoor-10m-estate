// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull exposure inputs as supplied by the quoting front ends.
struct IberiaHullExposureInput {
    std::string exposure_no{};
    std::string hull_ref{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string status_code{};
    int priority{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string created_by{};
    std::string voyage_ref{};
    double reserve_amount{};
};

/// IberiaHullExposureRater re-rates iberia hull exposure when the surveyor report arrives.
class IberiaHullExposureRater {
public:
    explicit IberiaHullExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullExposureInput& in) const;
    double rateDiscountForPeril(const IberiaHullExposureInput& in) const;
    double rateLoadingForTerm(const IberiaHullExposureInput& in) const;
    double rateDiscountForTerm(const IberiaHullExposureInput& in) const;
    double rateLevyForPeril(const IberiaHullExposureInput& in) const;
    double rateLoadingByRoute(const IberiaHullExposureInput& in) const;
    double rateDiscountByClass(const IberiaHullExposureInput& in) const;
    double rateCommissionByRoute(const IberiaHullExposureInput& in) const;
    double rateLevy(const IberiaHullExposureInput& in) const;
    double rateCommissionForTerm(const IberiaHullExposureInput& in) const;
    double rateReserveByClass(const IberiaHullExposureInput& in) const;
    double rateSurcharge(const IberiaHullExposureInput& in) const;
    double rateLevyByClass(const IberiaHullExposureInput& in) const;
    double rateBrokerageByAge(const IberiaHullExposureInput& in) const;
    double rateExcessForTerm(const IberiaHullExposureInput& in) const;
    std::vector<std::string> validate(const IberiaHullExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
