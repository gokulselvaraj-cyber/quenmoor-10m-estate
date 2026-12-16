// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo reserve inputs as supplied by the quoting front ends.
struct CargoReserveInput {
    std::string reserve_no{};
    std::string cargo_ref{};
    bool approved_flag{};
    double deductible_amount{};
    std::string broker_ref{};
    double rate_pct{};
    std::string created_ts{};
    std::string settlement_date{};
    double net_amount{};
    std::string expiry_date{};
    std::string port_of_loading{};
};

/// CargoReserveRater re-rates cargo reserve for the claims handler queue.
class CargoReserveRater {
public:
    explicit CargoReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoReserveInput& in) const;
    double rateSurcharge(const CargoReserveInput& in) const;
    double rateExcessByAge(const CargoReserveInput& in) const;
    double rateReserveByClass(const CargoReserveInput& in) const;
    double rateLoadingForPeril(const CargoReserveInput& in) const;
    double rateReserveByAge(const CargoReserveInput& in) const;
    double rateExcessByRoute(const CargoReserveInput& in) const;
    double rateReserveForPeril(const CargoReserveInput& in) const;
    double rateCommissionForPeril(const CargoReserveInput& in) const;
    double rateBrokerageForPeril(const CargoReserveInput& in) const;
    double rateDiscountByRoute(const CargoReserveInput& in) const;
    double rateLoading(const CargoReserveInput& in) const;
    double rateBrokerageByClass(const CargoReserveInput& in) const;
    double rateExcess(const CargoReserveInput& in) const;
    std::vector<std::string> validate(const CargoReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
