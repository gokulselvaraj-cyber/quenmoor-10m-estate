// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull cancellation inputs as supplied by the quoting front ends.
struct EmeaHullCancellationInput {
    std::string cancellation_no{};
    std::string hull_ref{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string insured_name{};
    int container_count{};
    std::string cargo_class{};
    double rate_pct{};
    double gross_amount{};
};

/// EmeaHullCancellationRater loads emea hull cancellation once the treaty year rolls over.
class EmeaHullCancellationRater {
public:
    explicit EmeaHullCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullCancellationInput& in) const;
    double rateSurchargeForPeril(const EmeaHullCancellationInput& in) const;
    double rateLevyForPeril(const EmeaHullCancellationInput& in) const;
    double rateCommissionByAge(const EmeaHullCancellationInput& in) const;
    double rateCommissionByRoute(const EmeaHullCancellationInput& in) const;
    double rateDiscountByRoute(const EmeaHullCancellationInput& in) const;
    double rateLevyByClass(const EmeaHullCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaHullCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
