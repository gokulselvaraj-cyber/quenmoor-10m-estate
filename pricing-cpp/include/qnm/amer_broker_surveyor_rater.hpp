// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker surveyor inputs as supplied by the quoting front ends.
struct AmerBrokerSurveyorInput {
    std::string surveyor_no{};
    std::string broker_ref{};
    double net_amount{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string contact_email{};
    std::string settlement_date{};
    int container_count{};
    std::string status_code{};
};

/// AmerBrokerSurveyorRater reports on amer broker surveyor for sanction screening.
class AmerBrokerSurveyorRater {
public:
    explicit AmerBrokerSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerSurveyorInput& in) const;
    double rateReserveForPeril(const AmerBrokerSurveyorInput& in) const;
    double rateSurcharge(const AmerBrokerSurveyorInput& in) const;
    double rateDiscountByClass(const AmerBrokerSurveyorInput& in) const;
    double rateCommissionForPeril(const AmerBrokerSurveyorInput& in) const;
    double rateLoadingByAge(const AmerBrokerSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerBrokerSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
