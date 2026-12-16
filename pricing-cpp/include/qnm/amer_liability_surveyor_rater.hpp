// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability surveyor inputs as supplied by the quoting front ends.
struct AmerLiabilitySurveyorInput {
    std::string surveyor_no{};
    std::string liability_ref{};
    std::string remarks{};
    std::string currency_code{};
    double tax_amount{};
    std::string created_by{};
    int line_count{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string updated_ts{};
};

/// AmerLiabilitySurveyorRater reconciles amer liability surveyor so finance can reconcile.
class AmerLiabilitySurveyorRater {
public:
    explicit AmerLiabilitySurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilitySurveyorInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilitySurveyorInput& in) const;
    double rateLevyByClass(const AmerLiabilitySurveyorInput& in) const;
    double rateReserveByClass(const AmerLiabilitySurveyorInput& in) const;
    double rateLevyForPeril(const AmerLiabilitySurveyorInput& in) const;
    std::vector<std::string> validate(const AmerLiabilitySurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
