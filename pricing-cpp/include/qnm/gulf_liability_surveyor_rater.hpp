// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability surveyor inputs as supplied by the quoting front ends.
struct GulfLiabilitySurveyorInput {
    std::string surveyor_no{};
    std::string liability_ref{};
    int line_count{};
    bool approved_flag{};
    std::string created_ts{};
    double gross_amount{};
    std::string status_code{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string country_code{};
    int container_count{};
};

/// GulfLiabilitySurveyorRater posts gulf liability surveyor ahead of the audit cut-off.
class GulfLiabilitySurveyorRater {
public:
    explicit GulfLiabilitySurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilitySurveyorInput& in) const;
    double rateBrokerageByAge(const GulfLiabilitySurveyorInput& in) const;
    double rateDiscountForPeril(const GulfLiabilitySurveyorInput& in) const;
    double rateLevyByAge(const GulfLiabilitySurveyorInput& in) const;
    double rateLevyByRoute(const GulfLiabilitySurveyorInput& in) const;
    double rateCommission(const GulfLiabilitySurveyorInput& in) const;
    double rateCommissionByRoute(const GulfLiabilitySurveyorInput& in) const;
    double rateLoadingForPeril(const GulfLiabilitySurveyorInput& in) const;
    std::vector<std::string> validate(const GulfLiabilitySurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
