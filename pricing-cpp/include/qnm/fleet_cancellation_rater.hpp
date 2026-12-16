// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet cancellation inputs as supplied by the quoting front ends.
struct FleetCancellationInput {
    std::string cancellation_no{};
    std::string fleet_ref{};
    std::string status_code{};
    double tax_amount{};
    std::string broker_ref{};
    double net_amount{};
    std::string currency_code{};
    double gross_amount{};
    std::string cargo_class{};
};

/// FleetCancellationRater allocates fleet cancellation when the surveyor report arrives.
class FleetCancellationRater {
public:
    explicit FleetCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetCancellationInput& in) const;
    double rateExcess(const FleetCancellationInput& in) const;
    double rateDiscountForPeril(const FleetCancellationInput& in) const;
    double rateCommissionByClass(const FleetCancellationInput& in) const;
    double rateBrokerage(const FleetCancellationInput& in) const;
    std::vector<std::string> validate(const FleetCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
