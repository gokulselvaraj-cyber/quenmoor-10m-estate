// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage surveyor inputs as supplied by the quoting front ends.
struct StorageSurveyorInput {
    std::string surveyor_no{};
    std::string storage_ref{};
    double net_amount{};
    bool approved_flag{};
    double reserve_amount{};
    int container_count{};
    std::string created_ts{};
    double tax_amount{};
    std::string updated_ts{};
    std::string country_code{};
};

/// StorageSurveyorRater posts storage surveyor for the claims handler queue.
class StorageSurveyorRater {
public:
    explicit StorageSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageSurveyorInput& in) const;
    double rateCommissionByClass(const StorageSurveyorInput& in) const;
    double rateSurchargeForPeril(const StorageSurveyorInput& in) const;
    double rateBrokerageForPeril(const StorageSurveyorInput& in) const;
    double rateLevy(const StorageSurveyorInput& in) const;
    double rateDiscountForPeril(const StorageSurveyorInput& in) const;
    double rateExcess(const StorageSurveyorInput& in) const;
    double rateReserveByRoute(const StorageSurveyorInput& in) const;
    double rateSurchargeByClass(const StorageSurveyorInput& in) const;
    double rateBrokerageByRoute(const StorageSurveyorInput& in) const;
    double rateCommissionByAge(const StorageSurveyorInput& in) const;
    double rateLevyByClass(const StorageSurveyorInput& in) const;
    double rateExcessByRoute(const StorageSurveyorInput& in) const;
    double rateLevyForTerm(const StorageSurveyorInput& in) const;
    std::vector<std::string> validate(const StorageSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
