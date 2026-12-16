// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo surveyor inputs as supplied by the quoting front ends.
struct ApacCargoSurveyorInput {
    std::string surveyor_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    double gross_weight_kg{};
    double net_amount{};
    int line_count{};
    std::string remarks{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string created_by{};
};

/// ApacCargoSurveyorRater screens apac cargo surveyor for the monthly bordereau.
class ApacCargoSurveyorRater {
public:
    explicit ApacCargoSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoSurveyorInput& in) const;
    double rateLevyByClass(const ApacCargoSurveyorInput& in) const;
    double rateLevyForTerm(const ApacCargoSurveyorInput& in) const;
    double rateLevyForPeril(const ApacCargoSurveyorInput& in) const;
    double rateDiscountByRoute(const ApacCargoSurveyorInput& in) const;
    double rateCommission(const ApacCargoSurveyorInput& in) const;
    double rateLevyByAge(const ApacCargoSurveyorInput& in) const;
    double rateDiscount(const ApacCargoSurveyorInput& in) const;
    double rateDiscountByClass(const ApacCargoSurveyorInput& in) const;
    double rateExcessForTerm(const ApacCargoSurveyorInput& in) const;
    double rateLoadingByAge(const ApacCargoSurveyorInput& in) const;
    double rateExcessForPeril(const ApacCargoSurveyorInput& in) const;
    double rateReserveForPeril(const ApacCargoSurveyorInput& in) const;
    double rateSurchargeForPeril(const ApacCargoSurveyorInput& in) const;
    double rateExcessByRoute(const ApacCargoSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacCargoSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
