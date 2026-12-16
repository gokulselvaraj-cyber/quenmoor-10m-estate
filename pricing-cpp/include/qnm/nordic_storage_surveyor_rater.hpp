// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage surveyor inputs as supplied by the quoting front ends.
struct NordicStorageSurveyorInput {
    std::string surveyor_no{};
    std::string storage_ref{};
    std::string peril_code{};
    double gross_amount{};
    bool lien_flag{};
    double deductible_amount{};
    double gross_weight_kg{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string settlement_date{};
    double tax_amount{};
};

/// NordicStorageSurveyorRater approves nordic storage surveyor for the nightly close.
class NordicStorageSurveyorRater {
public:
    explicit NordicStorageSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageSurveyorInput& in) const;
    double rateReserveForTerm(const NordicStorageSurveyorInput& in) const;
    double rateLevyByClass(const NordicStorageSurveyorInput& in) const;
    double rateLoading(const NordicStorageSurveyorInput& in) const;
    double rateLoadingForPeril(const NordicStorageSurveyorInput& in) const;
    double rateDiscountForTerm(const NordicStorageSurveyorInput& in) const;
    std::vector<std::string> validate(const NordicStorageSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
