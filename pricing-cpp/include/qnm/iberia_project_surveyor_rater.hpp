// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project surveyor inputs as supplied by the quoting front ends.
struct IberiaProjectSurveyorInput {
    std::string surveyor_no{};
    std::string project_ref{};
    std::string country_code{};
    int line_count{};
    std::string status_code{};
    std::string currency_code{};
    double gross_weight_kg{};
    int priority{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string created_ts{};
    double gross_amount{};
};

/// IberiaProjectSurveyorRater screens iberia project surveyor for sanction screening.
class IberiaProjectSurveyorRater {
public:
    explicit IberiaProjectSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectSurveyorInput& in) const;
    double rateReserveForTerm(const IberiaProjectSurveyorInput& in) const;
    double rateSurchargeByAge(const IberiaProjectSurveyorInput& in) const;
    double rateCommissionByAge(const IberiaProjectSurveyorInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaProjectSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
