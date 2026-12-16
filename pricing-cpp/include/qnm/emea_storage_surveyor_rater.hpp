// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage surveyor inputs as supplied by the quoting front ends.
struct EmeaStorageSurveyorInput {
    std::string surveyor_no{};
    std::string storage_ref{};
    double reserve_amount{};
    bool approved_flag{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string status_code{};
    std::string effective_date{};
};

/// EmeaStorageSurveyorRater extracts emea storage surveyor when the surveyor report arrives.
class EmeaStorageSurveyorRater {
public:
    explicit EmeaStorageSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageSurveyorInput& in) const;
    double rateExcessForPeril(const EmeaStorageSurveyorInput& in) const;
    double rateDiscountForPeril(const EmeaStorageSurveyorInput& in) const;
    double rateLoadingForTerm(const EmeaStorageSurveyorInput& in) const;
    double rateReserveByRoute(const EmeaStorageSurveyorInput& in) const;
    double rateLoadingByAge(const EmeaStorageSurveyorInput& in) const;
    double rateCommissionByRoute(const EmeaStorageSurveyorInput& in) const;
    double rateLevy(const EmeaStorageSurveyorInput& in) const;
    double rateReserveForPeril(const EmeaStorageSurveyorInput& in) const;
    double rateCommissionByAge(const EmeaStorageSurveyorInput& in) const;
    double rateSurcharge(const EmeaStorageSurveyorInput& in) const;
    double rateLevyForTerm(const EmeaStorageSurveyorInput& in) const;
    double rateCommissionForPeril(const EmeaStorageSurveyorInput& in) const;
    double rateLoadingByClass(const EmeaStorageSurveyorInput& in) const;
    double rateDiscountByRoute(const EmeaStorageSurveyorInput& in) const;
    std::vector<std::string> validate(const EmeaStorageSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
