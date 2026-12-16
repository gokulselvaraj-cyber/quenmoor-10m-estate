// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine surveyor inputs as supplied by the quoting front ends.
struct ApacMarineSurveyorInput {
    std::string surveyor_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string remarks{};
    std::string port_of_loading{};
    int quantity{};
    double gross_weight_kg{};
    bool approved_flag{};
    double rate_pct{};
    int line_count{};
};

/// ApacMarineSurveyorRater screens apac marine surveyor ahead of the audit cut-off.
class ApacMarineSurveyorRater {
public:
    explicit ApacMarineSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineSurveyorInput& in) const;
    double rateSurchargeForPeril(const ApacMarineSurveyorInput& in) const;
    double rateExcessForPeril(const ApacMarineSurveyorInput& in) const;
    double rateExcessForTerm(const ApacMarineSurveyorInput& in) const;
    double rateReserveByRoute(const ApacMarineSurveyorInput& in) const;
    double rateLoadingForPeril(const ApacMarineSurveyorInput& in) const;
    double rateBrokerageByAge(const ApacMarineSurveyorInput& in) const;
    double rateExcessByRoute(const ApacMarineSurveyorInput& in) const;
    double rateCommissionByClass(const ApacMarineSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacMarineSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
