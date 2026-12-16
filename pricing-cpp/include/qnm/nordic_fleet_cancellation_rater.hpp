// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet cancellation inputs as supplied by the quoting front ends.
struct NordicFleetCancellationInput {
    std::string cancellation_no{};
    std::string fleet_ref{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string status_code{};
    double rate_pct{};
    int priority{};
};

/// NordicFleetCancellationRater re-rates nordic fleet cancellation when the surveyor report arrives.
class NordicFleetCancellationRater {
public:
    explicit NordicFleetCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetCancellationInput& in) const;
    double rateReserveForTerm(const NordicFleetCancellationInput& in) const;
    double rateLevyForTerm(const NordicFleetCancellationInput& in) const;
    double rateReserveByAge(const NordicFleetCancellationInput& in) const;
    double rateBrokerageByAge(const NordicFleetCancellationInput& in) const;
    double rateCommissionByRoute(const NordicFleetCancellationInput& in) const;
    double rateDiscountByRoute(const NordicFleetCancellationInput& in) const;
    std::vector<std::string> validate(const NordicFleetCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
