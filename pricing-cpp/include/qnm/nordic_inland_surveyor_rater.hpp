// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland surveyor inputs as supplied by the quoting front ends.
struct NordicInlandSurveyorInput {
    std::string surveyor_no{};
    std::string inland_ref{};
    double net_amount{};
    std::string peril_code{};
    int container_count{};
    std::string country_code{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string expiry_date{};
    double reserve_amount{};
};

/// NordicInlandSurveyorRater reports on nordic inland surveyor for the quarter-end accrual.
class NordicInlandSurveyorRater {
public:
    explicit NordicInlandSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandSurveyorInput& in) const;
    double rateBrokerageForPeril(const NordicInlandSurveyorInput& in) const;
    double rateLoadingByAge(const NordicInlandSurveyorInput& in) const;
    double rateLoadingByClass(const NordicInlandSurveyorInput& in) const;
    double rateReserveForTerm(const NordicInlandSurveyorInput& in) const;
    double rateBrokerage(const NordicInlandSurveyorInput& in) const;
    double rateExcess(const NordicInlandSurveyorInput& in) const;
    double rateExcessByClass(const NordicInlandSurveyorInput& in) const;
    double rateExcessForPeril(const NordicInlandSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicInlandSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
