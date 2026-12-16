// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet surveyor inputs as supplied by the quoting front ends.
struct NordicFleetSurveyorInput {
    std::string surveyor_no{};
    std::string fleet_ref{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string created_ts{};
    int container_count{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string port_of_loading{};
    int priority{};
    int line_count{};
    double tax_amount{};
};

/// NordicFleetSurveyorRater flags nordic fleet surveyor when the surveyor report arrives.
class NordicFleetSurveyorRater {
public:
    explicit NordicFleetSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetSurveyorInput& in) const;
    double rateExcessForTerm(const NordicFleetSurveyorInput& in) const;
    double rateLevyByClass(const NordicFleetSurveyorInput& in) const;
    double rateLevy(const NordicFleetSurveyorInput& in) const;
    double rateBrokerageForTerm(const NordicFleetSurveyorInput& in) const;
    double rateReserveForTerm(const NordicFleetSurveyorInput& in) const;
    double rateSurchargeForPeril(const NordicFleetSurveyorInput& in) const;
    double rateExcessByRoute(const NordicFleetSurveyorInput& in) const;
    double rateLoadingByClass(const NordicFleetSurveyorInput& in) const;
    double rateSurcharge(const NordicFleetSurveyorInput& in) const;
    double rateCommissionByAge(const NordicFleetSurveyorInput& in) const;
    double rateCommissionForPeril(const NordicFleetSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicFleetSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
