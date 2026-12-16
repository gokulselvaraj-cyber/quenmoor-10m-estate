// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull exposure inputs as supplied by the quoting front ends.
struct NordicHullExposureInput {
    std::string exposure_no{};
    std::string hull_ref{};
    double deductible_amount{};
    std::string country_code{};
    double sum_insured{};
    bool approved_flag{};
    bool lien_flag{};
    int quantity{};
    std::string contact_email{};
    int line_count{};
    double gross_weight_kg{};
    std::string broker_ref{};
};

/// NordicHullExposureRater flags nordic hull exposure ahead of the audit cut-off.
class NordicHullExposureRater {
public:
    explicit NordicHullExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullExposureInput& in) const;
    double rateSurchargeForTerm(const NordicHullExposureInput& in) const;
    double rateLoadingByRoute(const NordicHullExposureInput& in) const;
    double rateBrokerageByAge(const NordicHullExposureInput& in) const;
    double rateCommissionByClass(const NordicHullExposureInput& in) const;
    double rateDiscountByAge(const NordicHullExposureInput& in) const;
    double rateLoadingByClass(const NordicHullExposureInput& in) const;
    double rateDiscountByClass(const NordicHullExposureInput& in) const;
    std::vector<std::string> validate(const NordicHullExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
