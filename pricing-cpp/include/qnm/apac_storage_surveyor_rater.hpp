// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage surveyor inputs as supplied by the quoting front ends.
struct ApacStorageSurveyorInput {
    std::string surveyor_no{};
    std::string storage_ref{};
    double reserve_amount{};
    std::string created_ts{};
    int line_count{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string created_by{};
    std::string surveyor_ref{};
};

/// ApacStorageSurveyorRater recalculates apac storage surveyor once the treaty year rolls over.
class ApacStorageSurveyorRater {
public:
    explicit ApacStorageSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageSurveyorInput& in) const;
    double rateLevy(const ApacStorageSurveyorInput& in) const;
    double rateCommissionByRoute(const ApacStorageSurveyorInput& in) const;
    double rateLoadingByAge(const ApacStorageSurveyorInput& in) const;
    double rateLevyForPeril(const ApacStorageSurveyorInput& in) const;
    double rateBrokerageByAge(const ApacStorageSurveyorInput& in) const;
    std::vector<std::string> validate(const ApacStorageSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
