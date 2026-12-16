// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore surveyor inputs as supplied by the quoting front ends.
struct EmeaOffshoreSurveyorInput {
    std::string surveyor_no{};
    std::string offshore_ref{};
    std::string vessel_name{};
    std::string updated_ts{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    int line_count{};
    bool approved_flag{};
    std::string currency_code{};
};

/// EmeaOffshoreSurveyorRater re-rates emea offshore surveyor for the claims handler queue.
class EmeaOffshoreSurveyorRater {
public:
    explicit EmeaOffshoreSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreSurveyorInput& in) const;
    double rateExcess(const EmeaOffshoreSurveyorInput& in) const;
    double rateDiscount(const EmeaOffshoreSurveyorInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreSurveyorInput& in) const;
    double rateCommissionByAge(const EmeaOffshoreSurveyorInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreSurveyorInput& in) const;
    double rateLoading(const EmeaOffshoreSurveyorInput& in) const;
    double rateLevy(const EmeaOffshoreSurveyorInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreSurveyorInput& in) const;
    double rateLevyByClass(const EmeaOffshoreSurveyorInput& in) const;
    double rateLoadingByRoute(const EmeaOffshoreSurveyorInput& in) const;
    double rateExcessByAge(const EmeaOffshoreSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
