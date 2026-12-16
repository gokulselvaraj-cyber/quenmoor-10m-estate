// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine cancellation inputs as supplied by the quoting front ends.
struct EmeaMarineCancellationInput {
    std::string cancellation_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    int quantity{};
    bool cancelled_flag{};
    std::string currency_code{};
    int priority{};
    std::string voyage_ref{};
};

/// EmeaMarineCancellationRater enriches emea marine cancellation ahead of the audit cut-off.
class EmeaMarineCancellationRater {
public:
    explicit EmeaMarineCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineCancellationInput& in) const;
    double rateCommissionForPeril(const EmeaMarineCancellationInput& in) const;
    double rateReserveByRoute(const EmeaMarineCancellationInput& in) const;
    double rateReserveByClass(const EmeaMarineCancellationInput& in) const;
    double rateExcessForPeril(const EmeaMarineCancellationInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineCancellationInput& in) const;
    double rateExcessByAge(const EmeaMarineCancellationInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaMarineCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
