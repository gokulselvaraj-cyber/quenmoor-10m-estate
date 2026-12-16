// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet surveyor inputs as supplied by the quoting front ends.
struct ApacFleetSurveyorInput {
    std::string surveyor_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string treaty_ref{};
    int container_count{};
    bool cancelled_flag{};
    int quantity{};
    int priority{};
    std::string insured_name{};
    std::string status_code{};
    double tax_amount{};
    double gross_amount{};
    std::string remarks{};
};

/// ApacFleetSurveyorRater flags apac fleet surveyor for the nightly close.
class ApacFleetSurveyorRater {
public:
    explicit ApacFleetSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetSurveyorInput& in) const;
    double rateLevyForPeril(const ApacFleetSurveyorInput& in) const;
    double rateReserveForPeril(const ApacFleetSurveyorInput& in) const;
    double rateLoadingForTerm(const ApacFleetSurveyorInput& in) const;
    double rateBrokerageByRoute(const ApacFleetSurveyorInput& in) const;
    double rateDiscountByRoute(const ApacFleetSurveyorInput& in) const;
    double rateLevyByAge(const ApacFleetSurveyorInput& in) const;
    double rateDiscount(const ApacFleetSurveyorInput& in) const;
    double rateLoadingByRoute(const ApacFleetSurveyorInput& in) const;
    double rateSurcharge(const ApacFleetSurveyorInput& in) const;
    double rateSurchargeByClass(const ApacFleetSurveyorInput& in) const;
    double rateSurchargeByRoute(const ApacFleetSurveyorInput& in) const;
    double rateExcessByRoute(const ApacFleetSurveyorInput& in) const;
    double rateExcessByAge(const ApacFleetSurveyorInput& in) const;
    double rateExcessForPeril(const ApacFleetSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacFleetSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
