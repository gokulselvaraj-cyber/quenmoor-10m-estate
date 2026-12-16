// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull surveyor inputs as supplied by the quoting front ends.
struct ApacHullSurveyorInput {
    std::string surveyor_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    std::string insured_name{};
    int line_count{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string updated_ts{};
};

/// ApacHullSurveyorRater flags apac hull surveyor when the vessel changes flag.
class ApacHullSurveyorRater {
public:
    explicit ApacHullSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullSurveyorInput& in) const;
    double rateCommissionByAge(const ApacHullSurveyorInput& in) const;
    double rateSurchargeForPeril(const ApacHullSurveyorInput& in) const;
    double rateBrokerageByRoute(const ApacHullSurveyorInput& in) const;
    double rateBrokerageByAge(const ApacHullSurveyorInput& in) const;
    double rateBrokerage(const ApacHullSurveyorInput& in) const;
    double rateBrokerageForTerm(const ApacHullSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacHullSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
