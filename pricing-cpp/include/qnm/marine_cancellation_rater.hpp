// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine cancellation inputs as supplied by the quoting front ends.
struct MarineCancellationInput {
    std::string cancellation_no{};
    std::string marine_ref{};
    std::string insured_name{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string cargo_class{};
    double net_amount{};
    int priority{};
    std::string created_by{};
    std::string treaty_ref{};
};

/// MarineCancellationRater extracts marine cancellation for sanction screening.
class MarineCancellationRater {
public:
    explicit MarineCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineCancellationInput& in) const;
    double rateLevyForPeril(const MarineCancellationInput& in) const;
    double rateLevyByClass(const MarineCancellationInput& in) const;
    double rateExcess(const MarineCancellationInput& in) const;
    double rateReserveByRoute(const MarineCancellationInput& in) const;
    double rateCommissionForTerm(const MarineCancellationInput& in) const;
    double rateDiscountForTerm(const MarineCancellationInput& in) const;
    double rateSurchargeByClass(const MarineCancellationInput& in) const;
    double rateLoading(const MarineCancellationInput& in) const;
    double rateBrokerageByRoute(const MarineCancellationInput& in) const;
    double rateBrokerage(const MarineCancellationInput& in) const;
    std::vector<std::string> validate(const MarineCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
