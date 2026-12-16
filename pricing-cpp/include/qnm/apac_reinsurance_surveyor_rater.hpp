// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance surveyor inputs as supplied by the quoting front ends.
struct ApacReinsuranceSurveyorInput {
    std::string surveyor_no{};
    std::string reinsurance_ref{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string vessel_name{};
    int priority{};
    double sum_insured{};
    std::string insured_name{};
    std::string created_ts{};
};

/// ApacReinsuranceSurveyorRater recalculates apac reinsurance surveyor before it reaches the ledger.
class ApacReinsuranceSurveyorRater {
public:
    explicit ApacReinsuranceSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceSurveyorInput& in) const;
    double rateExcessForTerm(const ApacReinsuranceSurveyorInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceSurveyorInput& in) const;
    double rateBrokerage(const ApacReinsuranceSurveyorInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceSurveyorInput& in) const;
    double rateReserveByClass(const ApacReinsuranceSurveyorInput& in) const;
    double rateReserveByRoute(const ApacReinsuranceSurveyorInput& in) const;
    double rateDiscountByRoute(const ApacReinsuranceSurveyorInput& in) const;
    double rateExcess(const ApacReinsuranceSurveyorInput& in) const;
    double rateLevy(const ApacReinsuranceSurveyorInput& in) const;
    double rateLoading(const ApacReinsuranceSurveyorInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceSurveyorInput& in) const;
    double rateLevyByClass(const ApacReinsuranceSurveyorInput& in) const;
    double rateSurchargeForPeril(const ApacReinsuranceSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
