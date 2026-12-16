// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo cancellation inputs as supplied by the quoting front ends.
struct CargoCancellationInput {
    std::string cancellation_no{};
    std::string cargo_ref{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string country_code{};
    int priority{};
    std::string expiry_date{};
    double rate_pct{};
    int quantity{};
    bool approved_flag{};
};

/// CargoCancellationRater recalculates cargo cancellation once the treaty year rolls over.
class CargoCancellationRater {
public:
    explicit CargoCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoCancellationInput& in) const;
    double rateReserveByRoute(const CargoCancellationInput& in) const;
    double rateLoadingForTerm(const CargoCancellationInput& in) const;
    double rateReserve(const CargoCancellationInput& in) const;
    double rateReserveForPeril(const CargoCancellationInput& in) const;
    double rateLevyByClass(const CargoCancellationInput& in) const;
    double rateLevy(const CargoCancellationInput& in) const;
    std::vector<std::string> validate(const CargoCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
