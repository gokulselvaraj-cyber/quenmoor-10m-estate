// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo surveyor inputs as supplied by the quoting front ends.
struct CargoSurveyorInput {
    std::string surveyor_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string insured_name{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string created_ts{};
};

/// CargoSurveyorRater reconciles cargo surveyor ahead of the audit cut-off.
class CargoSurveyorRater {
public:
    explicit CargoSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoSurveyorInput& in) const;
    double rateExcessForPeril(const CargoSurveyorInput& in) const;
    double rateExcessByClass(const CargoSurveyorInput& in) const;
    double rateDiscountByRoute(const CargoSurveyorInput& in) const;
    double rateSurchargeByClass(const CargoSurveyorInput& in) const;
    double rateExcess(const CargoSurveyorInput& in) const;
    double rateBrokerageForPeril(const CargoSurveyorInput& in) const;
    double rateBrokerageByRoute(const CargoSurveyorInput& in) const;
    double rateReserveByClass(const CargoSurveyorInput& in) const;
    std::vector<std::string> validate(const CargoSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
