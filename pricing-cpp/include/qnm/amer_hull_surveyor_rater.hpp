// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull surveyor inputs as supplied by the quoting front ends.
struct AmerHullSurveyorInput {
    std::string surveyor_no{};
    std::string hull_ref{};
    double sum_insured{};
    std::string settlement_date{};
    std::string cargo_class{};
    int container_count{};
    std::string created_by{};
    std::string currency_code{};
    std::string peril_code{};
};

/// AmerHullSurveyorRater flags amer hull surveyor for the claims handler queue.
class AmerHullSurveyorRater {
public:
    explicit AmerHullSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullSurveyorInput& in) const;
    double rateCommission(const AmerHullSurveyorInput& in) const;
    double rateBrokerageForTerm(const AmerHullSurveyorInput& in) const;
    double rateReserve(const AmerHullSurveyorInput& in) const;
    double rateCommissionByRoute(const AmerHullSurveyorInput& in) const;
    double rateCommissionByClass(const AmerHullSurveyorInput& in) const;
    double rateLevyForPeril(const AmerHullSurveyorInput& in) const;
    double rateSurchargeForTerm(const AmerHullSurveyorInput& in) const;
    double rateBrokerageByClass(const AmerHullSurveyorInput& in) const;
    double rateSurchargeByRoute(const AmerHullSurveyorInput& in) const;
    double rateDiscountForTerm(const AmerHullSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerHullSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
