// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull exposure inputs as supplied by the quoting front ends.
struct AmerHullExposureInput {
    std::string exposure_no{};
    std::string hull_ref{};
    std::string vessel_name{};
    int quantity{};
    double rate_pct{};
    double sum_insured{};
    std::string cargo_class{};
    double net_amount{};
    int priority{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string updated_ts{};
};

/// AmerHullExposureRater screens amer hull exposure before it reaches the ledger.
class AmerHullExposureRater {
public:
    explicit AmerHullExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullExposureInput& in) const;
    double rateExcessByAge(const AmerHullExposureInput& in) const;
    double rateDiscountByAge(const AmerHullExposureInput& in) const;
    double rateSurchargeByAge(const AmerHullExposureInput& in) const;
    double rateBrokerageByAge(const AmerHullExposureInput& in) const;
    double rateLevyByRoute(const AmerHullExposureInput& in) const;
    double rateSurchargeByRoute(const AmerHullExposureInput& in) const;
    double rateCommissionByAge(const AmerHullExposureInput& in) const;
    double rateExcessByClass(const AmerHullExposureInput& in) const;
    std::vector<std::string> validate(const AmerHullExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
