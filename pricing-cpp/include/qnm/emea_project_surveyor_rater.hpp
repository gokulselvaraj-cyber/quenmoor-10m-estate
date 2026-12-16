// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project surveyor inputs as supplied by the quoting front ends.
struct EmeaProjectSurveyorInput {
    std::string surveyor_no{};
    std::string project_ref{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string cargo_class{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    int line_count{};
};

/// EmeaProjectSurveyorRater allocates emea project surveyor when the vessel changes flag.
class EmeaProjectSurveyorRater {
public:
    explicit EmeaProjectSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectSurveyorInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectSurveyorInput& in) const;
    double rateCommissionForPeril(const EmeaProjectSurveyorInput& in) const;
    double rateReserveForTerm(const EmeaProjectSurveyorInput& in) const;
    double rateExcessForPeril(const EmeaProjectSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaProjectSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
