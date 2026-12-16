// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo surveyor inputs as supplied by the quoting front ends.
struct EmeaCargoSurveyorInput {
    std::string surveyor_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    double rate_pct{};
    std::string status_code{};
    std::string insured_name{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string remarks{};
    double reserve_amount{};
    int quantity{};
};

/// EmeaCargoSurveyorRater extracts emea cargo surveyor when the surveyor report arrives.
class EmeaCargoSurveyorRater {
public:
    explicit EmeaCargoSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoSurveyorInput& in) const;
    double rateCommissionByRoute(const EmeaCargoSurveyorInput& in) const;
    double rateDiscountForTerm(const EmeaCargoSurveyorInput& in) const;
    double rateLoadingForPeril(const EmeaCargoSurveyorInput& in) const;
    double rateExcessByRoute(const EmeaCargoSurveyorInput& in) const;
    double rateReserve(const EmeaCargoSurveyorInput& in) const;
    double rateDiscountByClass(const EmeaCargoSurveyorInput& in) const;
    double rateDiscountForPeril(const EmeaCargoSurveyorInput& in) const;
    double rateSurchargeByAge(const EmeaCargoSurveyorInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaCargoSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
