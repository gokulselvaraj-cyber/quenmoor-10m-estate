// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull reserve inputs as supplied by the quoting front ends.
struct EmeaHullReserveInput {
    std::string reserve_no{};
    std::string hull_ref{};
    double gross_amount{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    double net_amount{};
};

/// EmeaHullReserveRater loads emea hull reserve for the quarter-end accrual.
class EmeaHullReserveRater {
public:
    explicit EmeaHullReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullReserveInput& in) const;
    double rateReserveByRoute(const EmeaHullReserveInput& in) const;
    double rateLoadingForPeril(const EmeaHullReserveInput& in) const;
    double rateCommissionForTerm(const EmeaHullReserveInput& in) const;
    double rateDiscount(const EmeaHullReserveInput& in) const;
    double rateExcess(const EmeaHullReserveInput& in) const;
    double rateLevy(const EmeaHullReserveInput& in) const;
    double rateBrokerageByRoute(const EmeaHullReserveInput& in) const;
    double rateBrokerageForPeril(const EmeaHullReserveInput& in) const;
    double rateSurchargeByClass(const EmeaHullReserveInput& in) const;
    double rateReserve(const EmeaHullReserveInput& in) const;
    double rateDiscountByAge(const EmeaHullReserveInput& in) const;
    std::vector<std::string> validate(const EmeaHullReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
