// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance cancellation inputs as supplied by the quoting front ends.
struct NordicReinsuranceCancellationInput {
    std::string cancellation_no{};
    std::string reinsurance_ref{};
    double reserve_amount{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string expiry_date{};
    std::string country_code{};
    std::string cargo_class{};
    int container_count{};
    bool cancelled_flag{};
};

/// NordicReinsuranceCancellationRater extracts nordic reinsurance cancellation for the quarter-end accrual.
class NordicReinsuranceCancellationRater {
public:
    explicit NordicReinsuranceCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceCancellationInput& in) const;
    double rateDiscount(const NordicReinsuranceCancellationInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceCancellationInput& in) const;
    double rateSurchargeForTerm(const NordicReinsuranceCancellationInput& in) const;
    double rateReserveByAge(const NordicReinsuranceCancellationInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
