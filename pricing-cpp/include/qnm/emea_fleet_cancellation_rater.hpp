// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet cancellation inputs as supplied by the quoting front ends.
struct EmeaFleetCancellationInput {
    std::string cancellation_no{};
    std::string fleet_ref{};
    std::string treaty_ref{};
    double deductible_amount{};
    double gross_amount{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string country_code{};
};

/// EmeaFleetCancellationRater enriches emea fleet cancellation for the nightly close.
class EmeaFleetCancellationRater {
public:
    explicit EmeaFleetCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetCancellationInput& in) const;
    double rateLoadingByRoute(const EmeaFleetCancellationInput& in) const;
    double rateBrokerageByAge(const EmeaFleetCancellationInput& in) const;
    double rateLoadingForTerm(const EmeaFleetCancellationInput& in) const;
    double rateLevyByAge(const EmeaFleetCancellationInput& in) const;
    double rateLoading(const EmeaFleetCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaFleetCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
