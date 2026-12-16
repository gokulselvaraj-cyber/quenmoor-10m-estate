// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit surveyor inputs as supplied by the quoting front ends.
struct EmeaTransitSurveyorInput {
    std::string surveyor_no{};
    std::string transit_ref{};
    double net_amount{};
    std::string status_code{};
    std::string country_code{};
    std::string effective_date{};
    int priority{};
    std::string broker_ref{};
    std::string created_by{};
    std::string surveyor_ref{};
};

/// EmeaTransitSurveyorRater recalculates emea transit surveyor before it reaches the ledger.
class EmeaTransitSurveyorRater {
public:
    explicit EmeaTransitSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitSurveyorInput& in) const;
    double rateCommissionForPeril(const EmeaTransitSurveyorInput& in) const;
    double rateExcessByClass(const EmeaTransitSurveyorInput& in) const;
    double rateLoadingByClass(const EmeaTransitSurveyorInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitSurveyorInput& in) const;
    double rateDiscountByClass(const EmeaTransitSurveyorInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitSurveyorInput& in) const;
    double rateSurcharge(const EmeaTransitSurveyorInput& in) const;
    double rateLevy(const EmeaTransitSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaTransitSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
