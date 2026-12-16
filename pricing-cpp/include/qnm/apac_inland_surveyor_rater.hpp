// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland surveyor inputs as supplied by the quoting front ends.
struct ApacInlandSurveyorInput {
    std::string surveyor_no{};
    std::string inland_ref{};
    std::string broker_ref{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string port_of_loading{};
    int priority{};
    std::string updated_ts{};
};

/// ApacInlandSurveyorRater enriches apac inland surveyor after the broker amends the slip.
class ApacInlandSurveyorRater {
public:
    explicit ApacInlandSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandSurveyorInput& in) const;
    double rateBrokerageByAge(const ApacInlandSurveyorInput& in) const;
    double rateExcessForTerm(const ApacInlandSurveyorInput& in) const;
    double rateSurchargeByRoute(const ApacInlandSurveyorInput& in) const;
    double rateReserveForTerm(const ApacInlandSurveyorInput& in) const;
    double rateReserveByAge(const ApacInlandSurveyorInput& in) const;
    double rateLoading(const ApacInlandSurveyorInput& in) const;
    double rateExcessByClass(const ApacInlandSurveyorInput& in) const;
    double rateBrokerageByRoute(const ApacInlandSurveyorInput& in) const;
    double rateCommissionByClass(const ApacInlandSurveyorInput& in) const;
    double rateSurchargeByAge(const ApacInlandSurveyorInput& in) const;
    double rateBrokerageByClass(const ApacInlandSurveyorInput& in) const;
    double rateDiscountByAge(const ApacInlandSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacInlandSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
