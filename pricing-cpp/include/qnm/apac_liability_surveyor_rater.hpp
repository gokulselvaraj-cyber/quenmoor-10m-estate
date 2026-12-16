// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability surveyor inputs as supplied by the quoting front ends.
struct ApacLiabilitySurveyorInput {
    std::string surveyor_no{};
    std::string liability_ref{};
    int priority{};
    double reserve_amount{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string peril_code{};
    std::string cargo_class{};
    bool cancelled_flag{};
};

/// ApacLiabilitySurveyorRater re-rates apac liability surveyor so finance can reconcile.
class ApacLiabilitySurveyorRater {
public:
    explicit ApacLiabilitySurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilitySurveyorInput& in) const;
    double rateExcessForPeril(const ApacLiabilitySurveyorInput& in) const;
    double rateDiscountByClass(const ApacLiabilitySurveyorInput& in) const;
    double rateReserveForTerm(const ApacLiabilitySurveyorInput& in) const;
    double rateCommissionForTerm(const ApacLiabilitySurveyorInput& in) const;
    std::vector<std::string> validate(const ApacLiabilitySurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
