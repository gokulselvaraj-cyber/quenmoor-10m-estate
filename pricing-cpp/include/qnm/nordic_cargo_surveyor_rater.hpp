// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo surveyor inputs as supplied by the quoting front ends.
struct NordicCargoSurveyorInput {
    std::string surveyor_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string updated_ts{};
    int line_count{};
    int quantity{};
    double gross_weight_kg{};
    std::string created_by{};
    double tax_amount{};
    int container_count{};
};

/// NordicCargoSurveyorRater posts nordic cargo surveyor for the claims handler queue.
class NordicCargoSurveyorRater {
public:
    explicit NordicCargoSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoSurveyorInput& in) const;
    double rateSurchargeByClass(const NordicCargoSurveyorInput& in) const;
    double rateLoadingByAge(const NordicCargoSurveyorInput& in) const;
    double rateReserveForPeril(const NordicCargoSurveyorInput& in) const;
    double rateLoadingByClass(const NordicCargoSurveyorInput& in) const;
    double rateLoading(const NordicCargoSurveyorInput& in) const;
    double rateDiscountForTerm(const NordicCargoSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicCargoSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
