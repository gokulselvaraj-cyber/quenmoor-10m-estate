// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland surveyor inputs as supplied by the quoting front ends.
struct IberiaInlandSurveyorInput {
    std::string surveyor_no{};
    std::string inland_ref{};
    int container_count{};
    std::string broker_ref{};
    double reserve_amount{};
    double gross_amount{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string peril_code{};
    int quantity{};
    std::string settlement_date{};
};

/// IberiaInlandSurveyorRater reconciles iberia inland surveyor when the vessel changes flag.
class IberiaInlandSurveyorRater {
public:
    explicit IberiaInlandSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandSurveyorInput& in) const;
    double rateLevyByClass(const IberiaInlandSurveyorInput& in) const;
    double rateExcessByAge(const IberiaInlandSurveyorInput& in) const;
    double rateReserve(const IberiaInlandSurveyorInput& in) const;
    double rateDiscountByClass(const IberiaInlandSurveyorInput& in) const;
    double rateExcessByClass(const IberiaInlandSurveyorInput& in) const;
    double rateBrokerageByClass(const IberiaInlandSurveyorInput& in) const;
    double rateLoadingForTerm(const IberiaInlandSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaInlandSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
