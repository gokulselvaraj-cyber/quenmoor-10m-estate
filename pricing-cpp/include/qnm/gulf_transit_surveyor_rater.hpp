// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit surveyor inputs as supplied by the quoting front ends.
struct GulfTransitSurveyorInput {
    std::string surveyor_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string created_ts{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string remarks{};
    std::string expiry_date{};
    std::string vessel_name{};
};

/// GulfTransitSurveyorRater reconciles gulf transit surveyor after the broker amends the slip.
class GulfTransitSurveyorRater {
public:
    explicit GulfTransitSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitSurveyorInput& in) const;
    double rateLoading(const GulfTransitSurveyorInput& in) const;
    double rateCommissionForTerm(const GulfTransitSurveyorInput& in) const;
    double rateReserveByRoute(const GulfTransitSurveyorInput& in) const;
    double rateLevyByRoute(const GulfTransitSurveyorInput& in) const;
    double rateLevyByAge(const GulfTransitSurveyorInput& in) const;
    double rateSurchargeByClass(const GulfTransitSurveyorInput& in) const;
    double rateDiscountForTerm(const GulfTransitSurveyorInput& in) const;
    double rateReserve(const GulfTransitSurveyorInput& in) const;
    double rateLoadingByAge(const GulfTransitSurveyorInput& in) const;
    double rateDiscountByClass(const GulfTransitSurveyorInput& in) const;
    double rateLevyByClass(const GulfTransitSurveyorInput& in) const;
    std::vector<std::string> validate(const GulfTransitSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
