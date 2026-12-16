// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker surveyor inputs as supplied by the quoting front ends.
struct ApacBrokerSurveyorInput {
    std::string surveyor_no{};
    std::string broker_ref{};
    double sum_insured{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string created_ts{};
    bool lien_flag{};
    int line_count{};
};

/// ApacBrokerSurveyorRater screens apac broker surveyor before it reaches the ledger.
class ApacBrokerSurveyorRater {
public:
    explicit ApacBrokerSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerSurveyorInput& in) const;
    double rateLevyByClass(const ApacBrokerSurveyorInput& in) const;
    double rateCommissionByAge(const ApacBrokerSurveyorInput& in) const;
    double rateLevyByRoute(const ApacBrokerSurveyorInput& in) const;
    double rateLoadingByClass(const ApacBrokerSurveyorInput& in) const;
    double rateExcessByRoute(const ApacBrokerSurveyorInput& in) const;
    double rateExcess(const ApacBrokerSurveyorInput& in) const;
    double rateSurcharge(const ApacBrokerSurveyorInput& in) const;
    double rateReserveByAge(const ApacBrokerSurveyorInput& in) const;
    double rateCommissionForPeril(const ApacBrokerSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacBrokerSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
