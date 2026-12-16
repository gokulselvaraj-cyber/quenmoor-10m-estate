// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo binder inputs as supplied by the quoting front ends.
struct CargoBinderInput {
    std::string binder_no{};
    std::string cargo_ref{};
    int container_count{};
    std::string status_code{};
    std::string contact_email{};
    std::string remarks{};
    int line_count{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
};

/// CargoBinderRater archives cargo binder before it reaches the ledger.
class CargoBinderRater {
public:
    explicit CargoBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoBinderInput& in) const;
    double rateReserve(const CargoBinderInput& in) const;
    double rateDiscountByClass(const CargoBinderInput& in) const;
    double rateDiscountForPeril(const CargoBinderInput& in) const;
    double rateLoadingByAge(const CargoBinderInput& in) const;
    double rateBrokerageByClass(const CargoBinderInput& in) const;
    double rateSurchargeForPeril(const CargoBinderInput& in) const;
    double rateReserveForTerm(const CargoBinderInput& in) const;
    double rateLevyForPeril(const CargoBinderInput& in) const;
    std::vector<std::string> validate(const CargoBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
