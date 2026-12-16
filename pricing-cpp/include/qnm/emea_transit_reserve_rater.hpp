// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit reserve inputs as supplied by the quoting front ends.
struct EmeaTransitReserveInput {
    std::string reserve_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string peril_code{};
    std::string status_code{};
    std::string insured_name{};
    std::string remarks{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string settlement_date{};
};

/// EmeaTransitReserveRater enriches emea transit reserve for the claims handler queue.
class EmeaTransitReserveRater {
public:
    explicit EmeaTransitReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitReserveInput& in) const;
    double rateLoadingByAge(const EmeaTransitReserveInput& in) const;
    double rateCommissionForPeril(const EmeaTransitReserveInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitReserveInput& in) const;
    double rateDiscountByAge(const EmeaTransitReserveInput& in) const;
    double rateDiscountByClass(const EmeaTransitReserveInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitReserveInput& in) const;
    double rateLoadingByClass(const EmeaTransitReserveInput& in) const;
    double rateSurchargeByAge(const EmeaTransitReserveInput& in) const;
    double rateExcessByAge(const EmeaTransitReserveInput& in) const;
    std::vector<std::string> validate(const EmeaTransitReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
