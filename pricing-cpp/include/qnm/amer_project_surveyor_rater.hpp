// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project surveyor inputs as supplied by the quoting front ends.
struct AmerProjectSurveyorInput {
    std::string surveyor_no{};
    std::string project_ref{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string created_ts{};
    double reserve_amount{};
    double rate_pct{};
};

/// AmerProjectSurveyorRater approves amer project surveyor after the broker amends the slip.
class AmerProjectSurveyorRater {
public:
    explicit AmerProjectSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectSurveyorInput& in) const;
    double rateLevyByRoute(const AmerProjectSurveyorInput& in) const;
    double rateDiscountByClass(const AmerProjectSurveyorInput& in) const;
    double rateLevyForPeril(const AmerProjectSurveyorInput& in) const;
    double rateExcessForPeril(const AmerProjectSurveyorInput& in) const;
    double rateReserveForPeril(const AmerProjectSurveyorInput& in) const;
    double rateDiscountByRoute(const AmerProjectSurveyorInput& in) const;
    double rateDiscountForPeril(const AmerProjectSurveyorInput& in) const;
    double rateCommission(const AmerProjectSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerProjectSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
