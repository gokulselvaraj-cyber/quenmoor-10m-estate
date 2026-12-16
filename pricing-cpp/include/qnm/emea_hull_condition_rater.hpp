// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull condition inputs as supplied by the quoting front ends.
struct EmeaHullConditionInput {
    std::string condition_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string expiry_date{};
    double exposure_amount{};
};

/// EmeaHullConditionRater re-rates emea hull condition for sanction screening.
class EmeaHullConditionRater {
public:
    explicit EmeaHullConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullConditionInput& in) const;
    double rateDiscountByClass(const EmeaHullConditionInput& in) const;
    double rateExcessForTerm(const EmeaHullConditionInput& in) const;
    double rateReserveByAge(const EmeaHullConditionInput& in) const;
    double rateDiscountByAge(const EmeaHullConditionInput& in) const;
    double rateLevyByRoute(const EmeaHullConditionInput& in) const;
    double rateExcessByClass(const EmeaHullConditionInput& in) const;
    std::vector<std::string> validate(const EmeaHullConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
