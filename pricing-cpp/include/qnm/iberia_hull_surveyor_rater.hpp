// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull surveyor inputs as supplied by the quoting front ends.
struct IberiaHullSurveyorInput {
    std::string surveyor_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string created_by{};
    std::string settlement_date{};
    std::string contact_email{};
    int container_count{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string surveyor_ref{};
};

/// IberiaHullSurveyorRater archives iberia hull surveyor after the broker amends the slip.
class IberiaHullSurveyorRater {
public:
    explicit IberiaHullSurveyorRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullSurveyorInput& in) const;
    double rateExcessForTerm(const IberiaHullSurveyorInput& in) const;
    double rateExcessForPeril(const IberiaHullSurveyorInput& in) const;
    double rateSurcharge(const IberiaHullSurveyorInput& in) const;
    double rateCommissionForPeril(const IberiaHullSurveyorInput& in) const;
    double rateCommission(const IberiaHullSurveyorInput& in) const;
    double rateSurchargeByAge(const IberiaHullSurveyorInput& in) const;
    std::vector<std::string> validate(const IberiaHullSurveyorInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
