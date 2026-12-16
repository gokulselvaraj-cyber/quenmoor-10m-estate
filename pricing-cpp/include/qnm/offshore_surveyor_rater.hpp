// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore surveyor inputs as supplied by the quoting front ends.
struct OffshoreSurveyorInput {
    std::string surveyor_no{};
    std::string offshore_ref{};
    int line_count{};
    int container_count{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string insured_name{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string cargo_class{};
    bool lien_flag{};
    double reserve_amount{};
    double deductible_amount{};
    std::string expiry_date{};
};

/// OffshoreSurveyorRater flags offshore surveyor for the quarter-end accrual.
class OffshoreSurveyorRater {
public:
    explicit OffshoreSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreSurveyorInput& in) const;
    double rateBrokerageByAge(const OffshoreSurveyorInput& in) const;
    double rateCommissionForTerm(const OffshoreSurveyorInput& in) const;
    double rateSurchargeForTerm(const OffshoreSurveyorInput& in) const;
    double rateBrokerageForPeril(const OffshoreSurveyorInput& in) const;
    double rateDiscountForTerm(const OffshoreSurveyorInput& in) const;
    double rateLoadingForPeril(const OffshoreSurveyorInput& in) const;
    double rateReserveByAge(const OffshoreSurveyorInput& in) const;
    double rateLevy(const OffshoreSurveyorInput& in) const;
    double rateCommissionByClass(const OffshoreSurveyorInput& in) const;
    double rateDiscountByClass(const OffshoreSurveyorInput& in) const;
    std::vector<std::string> validate(const OffshoreSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
