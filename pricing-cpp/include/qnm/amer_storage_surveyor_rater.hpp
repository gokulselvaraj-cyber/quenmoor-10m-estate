// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage surveyor inputs as supplied by the quoting front ends.
struct AmerStorageSurveyorInput {
    std::string surveyor_no{};
    std::string storage_ref{};
    bool lien_flag{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    int quantity{};
    std::string currency_code{};
    double gross_amount{};
    double rate_pct{};
    double reserve_amount{};
    std::string voyage_ref{};
};

/// AmerStorageSurveyorRater screens amer storage surveyor when the vessel changes flag.
class AmerStorageSurveyorRater {
public:
    explicit AmerStorageSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageSurveyorInput& in) const;
    double rateLevyByClass(const AmerStorageSurveyorInput& in) const;
    double rateSurchargeByRoute(const AmerStorageSurveyorInput& in) const;
    double rateReserveByClass(const AmerStorageSurveyorInput& in) const;
    double rateBrokerage(const AmerStorageSurveyorInput& in) const;
    double rateCommissionByRoute(const AmerStorageSurveyorInput& in) const;
    double rateCommissionByClass(const AmerStorageSurveyorInput& in) const;
    double rateBrokerageByClass(const AmerStorageSurveyorInput& in) const;
    double rateReserveForPeril(const AmerStorageSurveyorInput& in) const;
    double rateBrokerageByRoute(const AmerStorageSurveyorInput& in) const;
    double rateDiscountByAge(const AmerStorageSurveyorInput& in) const;
    double rateLoading(const AmerStorageSurveyorInput& in) const;
    double rateExcessForPeril(const AmerStorageSurveyorInput& in) const;
    std::vector<std::string> validate(const AmerStorageSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
