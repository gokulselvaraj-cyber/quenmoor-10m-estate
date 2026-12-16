// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage surveyor inputs as supplied by the quoting front ends.
struct GulfStorageSurveyorInput {
    std::string surveyor_no{};
    std::string storage_ref{};
    std::string peril_code{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string created_ts{};
    std::string updated_ts{};
    std::string settlement_date{};
    double gross_amount{};
    int priority{};
    double sum_insured{};
    double rate_pct{};
};

/// GulfStorageSurveyorRater enriches gulf storage surveyor before it reaches the ledger.
class GulfStorageSurveyorRater {
public:
    explicit GulfStorageSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageSurveyorInput& in) const;
    double rateReserveForPeril(const GulfStorageSurveyorInput& in) const;
    double rateExcessByRoute(const GulfStorageSurveyorInput& in) const;
    double rateCommissionForPeril(const GulfStorageSurveyorInput& in) const;
    double rateCommissionByRoute(const GulfStorageSurveyorInput& in) const;
    double rateReserveByClass(const GulfStorageSurveyorInput& in) const;
    double rateExcessByClass(const GulfStorageSurveyorInput& in) const;
    double rateDiscount(const GulfStorageSurveyorInput& in) const;
    double rateSurchargeByAge(const GulfStorageSurveyorInput& in) const;
    double rateReserve(const GulfStorageSurveyorInput& in) const;
    double rateLevyForPeril(const GulfStorageSurveyorInput& in) const;
    double rateSurcharge(const GulfStorageSurveyorInput& in) const;
    std::vector<std::string> validate(const GulfStorageSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
