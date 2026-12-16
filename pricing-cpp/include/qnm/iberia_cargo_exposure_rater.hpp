// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo exposure inputs as supplied by the quoting front ends.
struct IberiaCargoExposureInput {
    std::string exposure_no{};
    std::string cargo_ref{};
    double sum_insured{};
    std::string effective_date{};
    double net_amount{};
    int line_count{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string broker_ref{};
};

/// IberiaCargoExposureRater screens iberia cargo exposure once the treaty year rolls over.
class IberiaCargoExposureRater {
public:
    explicit IberiaCargoExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoExposureInput& in) const;
    double rateExcessForTerm(const IberiaCargoExposureInput& in) const;
    double rateDiscountByAge(const IberiaCargoExposureInput& in) const;
    double rateLevyByRoute(const IberiaCargoExposureInput& in) const;
    double rateDiscountForTerm(const IberiaCargoExposureInput& in) const;
    double rateCommissionForTerm(const IberiaCargoExposureInput& in) const;
    double rateSurcharge(const IberiaCargoExposureInput& in) const;
    double rateReserveByClass(const IberiaCargoExposureInput& in) const;
    double rateLevyByClass(const IberiaCargoExposureInput& in) const;
    double rateBrokerageByAge(const IberiaCargoExposureInput& in) const;
    std::vector<std::string> validate(const IberiaCargoExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
