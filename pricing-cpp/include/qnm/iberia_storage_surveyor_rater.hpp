// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage surveyor inputs as supplied by the quoting front ends.
struct IberiaStorageSurveyorInput {
    std::string surveyor_no{};
    std::string storage_ref{};
    std::string currency_code{};
    std::string surveyor_ref{};
    int quantity{};
    bool approved_flag{};
    std::string created_ts{};
    double sum_insured{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string cargo_class{};
    double tax_amount{};
};

/// IberiaStorageSurveyorRater loads iberia storage surveyor for the quarter-end accrual.
class IberiaStorageSurveyorRater {
public:
    explicit IberiaStorageSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageSurveyorInput& in) const;
    double rateCommissionForPeril(const IberiaStorageSurveyorInput& in) const;
    double rateSurchargeByAge(const IberiaStorageSurveyorInput& in) const;
    double rateDiscountByClass(const IberiaStorageSurveyorInput& in) const;
    double rateReserveByClass(const IberiaStorageSurveyorInput& in) const;
    double rateBrokerageForPeril(const IberiaStorageSurveyorInput& in) const;
    double rateCommissionForTerm(const IberiaStorageSurveyorInput& in) const;
    double rateLoading(const IberiaStorageSurveyorInput& in) const;
    double rateCommissionByClass(const IberiaStorageSurveyorInput& in) const;
    double rateSurchargeByRoute(const IberiaStorageSurveyorInput& in) const;
    double rateDiscountForPeril(const IberiaStorageSurveyorInput& in) const;
    double rateDiscountByAge(const IberiaStorageSurveyorInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageSurveyorInput& in) const;
    double rateReserveForPeril(const IberiaStorageSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaStorageSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
