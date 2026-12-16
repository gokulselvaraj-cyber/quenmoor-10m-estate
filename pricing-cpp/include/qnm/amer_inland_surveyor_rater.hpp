// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland surveyor inputs as supplied by the quoting front ends.
struct AmerInlandSurveyorInput {
    std::string surveyor_no{};
    std::string inland_ref{};
    std::string cargo_class{};
    double gross_weight_kg{};
    double net_amount{};
    std::string status_code{};
    std::string created_by{};
    std::string contact_email{};
    std::string peril_code{};
};

/// AmerInlandSurveyorRater enriches amer inland surveyor so finance can reconcile.
class AmerInlandSurveyorRater {
public:
    explicit AmerInlandSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandSurveyorInput& in) const;
    double rateSurchargeByAge(const AmerInlandSurveyorInput& in) const;
    double rateLevy(const AmerInlandSurveyorInput& in) const;
    double rateSurchargeByRoute(const AmerInlandSurveyorInput& in) const;
    double rateDiscount(const AmerInlandSurveyorInput& in) const;
    double rateReserveByClass(const AmerInlandSurveyorInput& in) const;
    double rateReserve(const AmerInlandSurveyorInput& in) const;
    double rateSurchargeForPeril(const AmerInlandSurveyorInput& in) const;
    double rateLevyForTerm(const AmerInlandSurveyorInput& in) const;
    double rateDiscountForTerm(const AmerInlandSurveyorInput& in) const;
    double rateExcessForTerm(const AmerInlandSurveyorInput& in) const;
    double rateCommissionForTerm(const AmerInlandSurveyorInput& in) const;
    double rateExcess(const AmerInlandSurveyorInput& in) const;
    double rateDiscountForPeril(const AmerInlandSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerInlandSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
