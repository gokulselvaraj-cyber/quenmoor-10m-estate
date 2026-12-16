// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore surveyor inputs as supplied by the quoting front ends.
struct ApacOffshoreSurveyorInput {
    std::string surveyor_no{};
    std::string offshore_ref{};
    int priority{};
    bool lien_flag{};
    std::string remarks{};
    std::string vessel_name{};
    int quantity{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string peril_code{};
};

/// ApacOffshoreSurveyorRater reverses apac offshore surveyor before it reaches the ledger.
class ApacOffshoreSurveyorRater {
public:
    explicit ApacOffshoreSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreSurveyorInput& in) const;
    double rateCommission(const ApacOffshoreSurveyorInput& in) const;
    double rateCommissionForTerm(const ApacOffshoreSurveyorInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreSurveyorInput& in) const;
    double rateDiscountByRoute(const ApacOffshoreSurveyorInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreSurveyorInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreSurveyorInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreSurveyorInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreSurveyorInput& in) const;
    double rateReserveByRoute(const ApacOffshoreSurveyorInput& in) const;
    double rateLevyByClass(const ApacOffshoreSurveyorInput& in) const;
    double rateLoadingByRoute(const ApacOffshoreSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
