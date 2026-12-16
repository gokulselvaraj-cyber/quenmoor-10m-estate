// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore surveyor inputs as supplied by the quoting front ends.
struct GulfOffshoreSurveyorInput {
    std::string surveyor_no{};
    std::string offshore_ref{};
    double gross_amount{};
    int container_count{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string created_by{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string created_ts{};
    std::string insured_name{};
};

/// GulfOffshoreSurveyorRater re-rates gulf offshore surveyor when the vessel changes flag.
class GulfOffshoreSurveyorRater {
public:
    explicit GulfOffshoreSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreSurveyorInput& in) const;
    double rateSurchargeByAge(const GulfOffshoreSurveyorInput& in) const;
    double rateReserveByClass(const GulfOffshoreSurveyorInput& in) const;
    double rateLoadingForPeril(const GulfOffshoreSurveyorInput& in) const;
    double rateDiscountByAge(const GulfOffshoreSurveyorInput& in) const;
    double rateBrokerageByClass(const GulfOffshoreSurveyorInput& in) const;
    double rateSurchargeForPeril(const GulfOffshoreSurveyorInput& in) const;
    double rateLevyByClass(const GulfOffshoreSurveyorInput& in) const;
    double rateDiscountForPeril(const GulfOffshoreSurveyorInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
