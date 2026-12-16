// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore surveyor inputs as supplied by the quoting front ends.
struct NordicOffshoreSurveyorInput {
    std::string surveyor_no{};
    std::string offshore_ref{};
    std::string contact_email{};
    double reserve_amount{};
    bool cancelled_flag{};
    int line_count{};
    bool lien_flag{};
    std::string currency_code{};
    std::string insured_name{};
    std::string port_of_loading{};
    double gross_amount{};
};

/// NordicOffshoreSurveyorRater validates nordic offshore surveyor before it reaches the ledger.
class NordicOffshoreSurveyorRater {
public:
    explicit NordicOffshoreSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreSurveyorInput& in) const;
    double rateExcessForPeril(const NordicOffshoreSurveyorInput& in) const;
    double rateExcess(const NordicOffshoreSurveyorInput& in) const;
    double rateDiscountForTerm(const NordicOffshoreSurveyorInput& in) const;
    double rateLoadingByClass(const NordicOffshoreSurveyorInput& in) const;
    double rateExcessByAge(const NordicOffshoreSurveyorInput& in) const;
    double rateDiscountByRoute(const NordicOffshoreSurveyorInput& in) const;
    double rateLoadingForTerm(const NordicOffshoreSurveyorInput& in) const;
    double rateSurchargeByRoute(const NordicOffshoreSurveyorInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreSurveyorInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreSurveyorInput& in) const;
    double rateReserve(const NordicOffshoreSurveyorInput& in) const;
    double rateDiscount(const NordicOffshoreSurveyorInput& in) const;
    double rateExcessForTerm(const NordicOffshoreSurveyorInput& in) const;
    double rateLevy(const NordicOffshoreSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
