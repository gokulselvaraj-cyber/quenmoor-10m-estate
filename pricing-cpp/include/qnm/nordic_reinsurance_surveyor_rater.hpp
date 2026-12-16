// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance surveyor inputs as supplied by the quoting front ends.
struct NordicReinsuranceSurveyorInput {
    std::string surveyor_no{};
    std::string reinsurance_ref{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string cargo_class{};
    double rate_pct{};
    std::string broker_ref{};
    int quantity{};
    int container_count{};
    std::string remarks{};
    bool approved_flag{};
    double gross_weight_kg{};
};

/// NordicReinsuranceSurveyorRater approves nordic reinsurance surveyor so finance can reconcile.
class NordicReinsuranceSurveyorRater {
public:
    explicit NordicReinsuranceSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceSurveyorInput& in) const;
    double rateSurchargeForPeril(const NordicReinsuranceSurveyorInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceSurveyorInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceSurveyorInput& in) const;
    double rateSurcharge(const NordicReinsuranceSurveyorInput& in) const;
    double rateBrokerage(const NordicReinsuranceSurveyorInput& in) const;
    double rateLevyByClass(const NordicReinsuranceSurveyorInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceSurveyorInput& in) const;
    double rateCommission(const NordicReinsuranceSurveyorInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceSurveyorInput& in) const;
    double rateLevy(const NordicReinsuranceSurveyorInput& in) const;
    double rateLevyForPeril(const NordicReinsuranceSurveyorInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
