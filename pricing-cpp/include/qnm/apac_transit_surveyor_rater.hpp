// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit surveyor inputs as supplied by the quoting front ends.
struct ApacTransitSurveyorInput {
    std::string surveyor_no{};
    std::string transit_ref{};
    int line_count{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string updated_ts{};
    double gross_amount{};
    std::string created_by{};
    bool cancelled_flag{};
};

/// ApacTransitSurveyorRater reverses apac transit surveyor before it reaches the ledger.
class ApacTransitSurveyorRater {
public:
    explicit ApacTransitSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitSurveyorInput& in) const;
    double rateReserveForTerm(const ApacTransitSurveyorInput& in) const;
    double rateBrokerageForTerm(const ApacTransitSurveyorInput& in) const;
    double rateLevy(const ApacTransitSurveyorInput& in) const;
    double rateDiscountForPeril(const ApacTransitSurveyorInput& in) const;
    double rateReserveByRoute(const ApacTransitSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacTransitSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
