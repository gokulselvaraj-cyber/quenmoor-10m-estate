// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance surveyor inputs as supplied by the quoting front ends.
struct EmeaReinsuranceSurveyorInput {
    std::string surveyor_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    bool approved_flag{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string updated_ts{};
    std::string country_code{};
    double rate_pct{};
    double reserve_amount{};
};

/// EmeaReinsuranceSurveyorRater re-rates emea reinsurance surveyor once the treaty year rolls over.
class EmeaReinsuranceSurveyorRater {
public:
    explicit EmeaReinsuranceSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceSurveyorInput& in) const;
    double rateLoadingForPeril(const EmeaReinsuranceSurveyorInput& in) const;
    double rateExcess(const EmeaReinsuranceSurveyorInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsuranceSurveyorInput& in) const;
    double rateReserveByClass(const EmeaReinsuranceSurveyorInput& in) const;
    double rateLevyForPeril(const EmeaReinsuranceSurveyorInput& in) const;
    double rateReserveForPeril(const EmeaReinsuranceSurveyorInput& in) const;
    double rateBrokerageByRoute(const EmeaReinsuranceSurveyorInput& in) const;
    double rateLevyByAge(const EmeaReinsuranceSurveyorInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceSurveyorInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
