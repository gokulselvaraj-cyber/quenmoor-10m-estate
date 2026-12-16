// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull surveyor inputs as supplied by the quoting front ends.
struct EmeaHullSurveyorInput {
    std::string surveyor_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string created_ts{};
    bool approved_flag{};
    double rate_pct{};
    std::string country_code{};
    double net_amount{};
    int priority{};
    int quantity{};
    std::string expiry_date{};
    std::string vessel_name{};
};

/// EmeaHullSurveyorRater reverses emea hull surveyor for the nightly close.
class EmeaHullSurveyorRater {
public:
    explicit EmeaHullSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullSurveyorInput& in) const;
    double rateLevyForTerm(const EmeaHullSurveyorInput& in) const;
    double rateCommissionByRoute(const EmeaHullSurveyorInput& in) const;
    double rateCommissionForPeril(const EmeaHullSurveyorInput& in) const;
    double rateDiscountByRoute(const EmeaHullSurveyorInput& in) const;
    double rateLoadingByAge(const EmeaHullSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaHullSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
