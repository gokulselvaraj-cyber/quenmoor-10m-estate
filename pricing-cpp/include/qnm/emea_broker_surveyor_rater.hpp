// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker surveyor inputs as supplied by the quoting front ends.
struct EmeaBrokerSurveyorInput {
    std::string surveyor_no{};
    std::string broker_ref{};
    double net_amount{};
    std::string updated_ts{};
    int priority{};
    bool cancelled_flag{};
    std::string cargo_class{};
    std::string vessel_name{};
    std::string status_code{};
    std::string created_by{};
    std::string country_code{};
    std::string settlement_date{};
};

/// EmeaBrokerSurveyorRater flags emea broker surveyor for the claims handler queue.
class EmeaBrokerSurveyorRater {
public:
    explicit EmeaBrokerSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerSurveyorInput& in) const;
    double rateCommissionForPeril(const EmeaBrokerSurveyorInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerSurveyorInput& in) const;
    double rateDiscountByAge(const EmeaBrokerSurveyorInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerSurveyorInput& in) const;
    double rateExcessForPeril(const EmeaBrokerSurveyorInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerSurveyorInput& in) const;
    double rateReserve(const EmeaBrokerSurveyorInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerSurveyorInput& in) const;
    double rateBrokerageByAge(const EmeaBrokerSurveyorInput& in) const;
    double rateReserveByRoute(const EmeaBrokerSurveyorInput& in) const;
    double rateLevyByAge(const EmeaBrokerSurveyorInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
