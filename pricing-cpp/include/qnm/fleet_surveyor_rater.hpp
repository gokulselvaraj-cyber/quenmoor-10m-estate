// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet surveyor inputs as supplied by the quoting front ends.
struct FleetSurveyorInput {
    std::string surveyor_no{};
    std::string fleet_ref{};
    double sum_insured{};
    std::string settlement_date{};
    std::string vessel_name{};
    int priority{};
    std::string contact_email{};
    std::string created_ts{};
    int container_count{};
    std::string currency_code{};
    std::string port_of_loading{};
};

/// FleetSurveyorRater archives fleet surveyor once the treaty year rolls over.
class FleetSurveyorRater {
public:
    explicit FleetSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetSurveyorInput& in) const;
    double rateBrokerageForPeril(const FleetSurveyorInput& in) const;
    double rateLoadingByAge(const FleetSurveyorInput& in) const;
    double rateLevyByClass(const FleetSurveyorInput& in) const;
    double rateReserve(const FleetSurveyorInput& in) const;
    double rateExcessForPeril(const FleetSurveyorInput& in) const;
    std::vector<std::string> validate(const FleetSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
