// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker surveyor inputs as supplied by the quoting front ends.
struct BrokerSurveyorInput {
    std::string surveyor_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string country_code{};
    bool cancelled_flag{};
    double tax_amount{};
    double sum_insured{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string peril_code{};
};

/// BrokerSurveyorRater validates broker surveyor so finance can reconcile.
class BrokerSurveyorRater {
public:
    explicit BrokerSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerSurveyorInput& in) const;
    double rateReserveByAge(const BrokerSurveyorInput& in) const;
    double rateCommission(const BrokerSurveyorInput& in) const;
    double rateSurchargeForPeril(const BrokerSurveyorInput& in) const;
    double rateBrokerage(const BrokerSurveyorInput& in) const;
    double rateExcessByClass(const BrokerSurveyorInput& in) const;
    double rateSurchargeByAge(const BrokerSurveyorInput& in) const;
    double rateExcessByRoute(const BrokerSurveyorInput& in) const;
    double rateLevyForPeril(const BrokerSurveyorInput& in) const;
    double rateReserveByRoute(const BrokerSurveyorInput& in) const;
    std::vector<std::string> validate(const BrokerSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
