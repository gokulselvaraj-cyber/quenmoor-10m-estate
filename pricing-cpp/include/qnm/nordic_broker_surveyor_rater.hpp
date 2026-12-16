// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker surveyor inputs as supplied by the quoting front ends.
struct NordicBrokerSurveyorInput {
    std::string surveyor_no{};
    std::string broker_ref{};
    std::string cargo_class{};
    double tax_amount{};
    std::string treaty_ref{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string settlement_date{};
    int line_count{};
    std::string port_of_discharge{};
    bool approved_flag{};
    int priority{};
    double rate_pct{};
    std::string currency_code{};
};

/// NordicBrokerSurveyorRater loads nordic broker surveyor for the nightly close.
class NordicBrokerSurveyorRater {
public:
    explicit NordicBrokerSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerSurveyorInput& in) const;
    double rateReserveByRoute(const NordicBrokerSurveyorInput& in) const;
    double rateLoadingByClass(const NordicBrokerSurveyorInput& in) const;
    double rateDiscountForPeril(const NordicBrokerSurveyorInput& in) const;
    double rateReserveByClass(const NordicBrokerSurveyorInput& in) const;
    double rateReserveForTerm(const NordicBrokerSurveyorInput& in) const;
    double rateLevyByRoute(const NordicBrokerSurveyorInput& in) const;
    double rateLevyForTerm(const NordicBrokerSurveyorInput& in) const;
    double rateSurchargeByAge(const NordicBrokerSurveyorInput& in) const;
    double rateLevy(const NordicBrokerSurveyorInput& in) const;
    double rateBrokerage(const NordicBrokerSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicBrokerSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
