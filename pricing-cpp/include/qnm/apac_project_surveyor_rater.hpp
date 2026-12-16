// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project surveyor inputs as supplied by the quoting front ends.
struct ApacProjectSurveyorInput {
    std::string surveyor_no{};
    std::string project_ref{};
    std::string country_code{};
    double gross_amount{};
    std::string created_ts{};
    double reserve_amount{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string updated_ts{};
    double net_amount{};
};

/// ApacProjectSurveyorRater enriches apac project surveyor for the nightly close.
class ApacProjectSurveyorRater {
public:
    explicit ApacProjectSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectSurveyorInput& in) const;
    double rateSurchargeForPeril(const ApacProjectSurveyorInput& in) const;
    double rateCommissionByRoute(const ApacProjectSurveyorInput& in) const;
    double rateSurcharge(const ApacProjectSurveyorInput& in) const;
    double rateExcessByClass(const ApacProjectSurveyorInput& in) const;
    double rateExcessForTerm(const ApacProjectSurveyorInput& in) const;
    double rateLoadingByAge(const ApacProjectSurveyorInput& in) const;
    double rateLoadingByClass(const ApacProjectSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacProjectSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
