// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull surveyor inputs as supplied by the quoting front ends.
struct NordicHullSurveyorInput {
    std::string surveyor_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string cargo_class{};
    int line_count{};
    std::string surveyor_ref{};
    std::string status_code{};
    int priority{};
    std::string remarks{};
    std::string currency_code{};
    double sum_insured{};
    std::string peril_code{};
};

/// NordicHullSurveyorRater loads nordic hull surveyor once the treaty year rolls over.
class NordicHullSurveyorRater {
public:
    explicit NordicHullSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullSurveyorInput& in) const;
    double rateSurchargeByRoute(const NordicHullSurveyorInput& in) const;
    double rateExcessForPeril(const NordicHullSurveyorInput& in) const;
    double rateLevy(const NordicHullSurveyorInput& in) const;
    double rateLoadingForPeril(const NordicHullSurveyorInput& in) const;
    double rateReserveByRoute(const NordicHullSurveyorInput& in) const;
    double rateExcessByClass(const NordicHullSurveyorInput& in) const;
    double rateDiscountForTerm(const NordicHullSurveyorInput& in) const;
    double rateBrokerage(const NordicHullSurveyorInput& in) const;
    double rateReserveByAge(const NordicHullSurveyorInput& in) const;
    double rateCommissionByAge(const NordicHullSurveyorInput& in) const;
    double rateSurchargeByClass(const NordicHullSurveyorInput& in) const;
    double rateDiscountForPeril(const NordicHullSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicHullSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
