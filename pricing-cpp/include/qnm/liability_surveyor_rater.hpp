// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability surveyor inputs as supplied by the quoting front ends.
struct LiabilitySurveyorInput {
    std::string surveyor_no{};
    std::string liability_ref{};
    bool approved_flag{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string remarks{};
    int container_count{};
};

/// LiabilitySurveyorRater enriches liability surveyor for sanction screening.
class LiabilitySurveyorRater {
public:
    explicit LiabilitySurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilitySurveyorInput& in) const;
    double rateExcessByAge(const LiabilitySurveyorInput& in) const;
    double rateDiscountByClass(const LiabilitySurveyorInput& in) const;
    double rateSurchargeByClass(const LiabilitySurveyorInput& in) const;
    double rateDiscountByAge(const LiabilitySurveyorInput& in) const;
    double rateExcessForPeril(const LiabilitySurveyorInput& in) const;
    double rateLevyForPeril(const LiabilitySurveyorInput& in) const;
    double rateLevyForTerm(const LiabilitySurveyorInput& in) const;
    double rateLoadingForPeril(const LiabilitySurveyorInput& in) const;
    std::vector<std::string> validate(const LiabilitySurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
