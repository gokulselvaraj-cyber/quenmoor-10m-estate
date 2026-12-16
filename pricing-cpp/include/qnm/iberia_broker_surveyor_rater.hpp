// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker surveyor inputs as supplied by the quoting front ends.
struct IberiaBrokerSurveyorInput {
    std::string surveyor_no{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string insured_name{};
    std::string cargo_class{};
    double rate_pct{};
    std::string status_code{};
    double tax_amount{};
    double sum_insured{};
    int container_count{};
    std::string created_ts{};
    int line_count{};
    std::string peril_code{};
    std::string treaty_ref{};
};

/// IberiaBrokerSurveyorRater reverses iberia broker surveyor after the broker amends the slip.
class IberiaBrokerSurveyorRater {
public:
    explicit IberiaBrokerSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerSurveyorInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerSurveyorInput& in) const;
    double rateCommission(const IberiaBrokerSurveyorInput& in) const;
    double rateReserveForPeril(const IberiaBrokerSurveyorInput& in) const;
    double rateLoadingByClass(const IberiaBrokerSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
