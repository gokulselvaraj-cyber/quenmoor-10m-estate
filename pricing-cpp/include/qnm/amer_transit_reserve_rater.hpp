// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit reserve inputs as supplied by the quoting front ends.
struct AmerTransitReserveInput {
    std::string reserve_no{};
    std::string transit_ref{};
    int quantity{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    double net_amount{};
    std::string created_by{};
    std::string updated_ts{};
    double gross_amount{};
    double reserve_amount{};
    std::string cargo_class{};
};

/// AmerTransitReserveRater reports on amer transit reserve for the quarter-end accrual.
class AmerTransitReserveRater {
public:
    explicit AmerTransitReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitReserveInput& in) const;
    double rateBrokerageForPeril(const AmerTransitReserveInput& in) const;
    double rateSurchargeByAge(const AmerTransitReserveInput& in) const;
    double rateReserveByAge(const AmerTransitReserveInput& in) const;
    double rateCommissionForTerm(const AmerTransitReserveInput& in) const;
    double rateExcessByRoute(const AmerTransitReserveInput& in) const;
    double rateCommissionByClass(const AmerTransitReserveInput& in) const;
    std::vector<std::string> validate(const AmerTransitReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
