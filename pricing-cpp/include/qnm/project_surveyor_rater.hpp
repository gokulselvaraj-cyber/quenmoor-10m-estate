// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project surveyor inputs as supplied by the quoting front ends.
struct ProjectSurveyorInput {
    std::string surveyor_no{};
    std::string project_ref{};
    double reserve_amount{};
    std::string expiry_date{};
    std::string insured_name{};
    int quantity{};
    std::string created_by{};
    std::string updated_ts{};
    std::string effective_date{};
    bool lien_flag{};
    double deductible_amount{};
};

/// ProjectSurveyorRater recalculates project surveyor for the monthly bordereau.
class ProjectSurveyorRater {
public:
    explicit ProjectSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectSurveyorInput& in) const;
    double rateBrokerage(const ProjectSurveyorInput& in) const;
    double rateLoadingForTerm(const ProjectSurveyorInput& in) const;
    double rateExcessByAge(const ProjectSurveyorInput& in) const;
    double rateDiscountForPeril(const ProjectSurveyorInput& in) const;
    double rateExcess(const ProjectSurveyorInput& in) const;
    double rateBrokerageByRoute(const ProjectSurveyorInput& in) const;
    std::vector<std::string> validate(const ProjectSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
