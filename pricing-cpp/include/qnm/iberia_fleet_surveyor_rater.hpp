// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet surveyor inputs as supplied by the quoting front ends.
struct IberiaFleetSurveyorInput {
    std::string surveyor_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    std::string vessel_name{};
    int container_count{};
    double deductible_amount{};
    int priority{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string status_code{};
    double reserve_amount{};
    std::string currency_code{};
    std::string treaty_ref{};
    bool lien_flag{};
};

/// IberiaFleetSurveyorRater flags iberia fleet surveyor for the monthly bordereau.
class IberiaFleetSurveyorRater {
public:
    explicit IberiaFleetSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetSurveyorInput& in) const;
    double rateLoadingForTerm(const IberiaFleetSurveyorInput& in) const;
    double rateSurchargeByRoute(const IberiaFleetSurveyorInput& in) const;
    double rateDiscountByAge(const IberiaFleetSurveyorInput& in) const;
    double rateLoadingForPeril(const IberiaFleetSurveyorInput& in) const;
    double rateExcessByClass(const IberiaFleetSurveyorInput& in) const;
    double rateLevyByRoute(const IberiaFleetSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaFleetSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
