// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland surveyor inputs as supplied by the quoting front ends.
struct EmeaInlandSurveyorInput {
    std::string surveyor_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string peril_code{};
    std::string remarks{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string settlement_date{};
    double deductible_amount{};
    int line_count{};
};

/// EmeaInlandSurveyorRater archives emea inland surveyor for sanction screening.
class EmeaInlandSurveyorRater {
public:
    explicit EmeaInlandSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandSurveyorInput& in) const;
    double rateCommissionForTerm(const EmeaInlandSurveyorInput& in) const;
    double rateExcessForTerm(const EmeaInlandSurveyorInput& in) const;
    double rateLoadingForTerm(const EmeaInlandSurveyorInput& in) const;
    double rateDiscountByRoute(const EmeaInlandSurveyorInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandSurveyorInput& in) const;
    double rateExcessByClass(const EmeaInlandSurveyorInput& in) const;
    double rateLoadingByRoute(const EmeaInlandSurveyorInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandSurveyorInput& in) const;
    double rateLevyByAge(const EmeaInlandSurveyorInput& in) const;
    double rateLoadingByAge(const EmeaInlandSurveyorInput& in) const;
    double rateLevyByClass(const EmeaInlandSurveyorInput& in) const;
    double rateExcessByAge(const EmeaInlandSurveyorInput& in) const;
    double rateReserveByClass(const EmeaInlandSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaInlandSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
