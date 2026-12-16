// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo salvage inputs as supplied by the quoting front ends.
struct CargoSalvageInput {
    std::string salvage_no{};
    std::string cargo_ref{};
    std::string country_code{};
    double reserve_amount{};
    double net_amount{};
    std::string created_by{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string updated_ts{};
    int priority{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string cargo_class{};
};

/// CargoSalvageRater validates cargo salvage so finance can reconcile.
class CargoSalvageRater {
public:
    explicit CargoSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoSalvageInput& in) const;
    double rateLevyByClass(const CargoSalvageInput& in) const;
    double rateBrokerageForPeril(const CargoSalvageInput& in) const;
    double rateLoadingForPeril(const CargoSalvageInput& in) const;
    double rateExcessByClass(const CargoSalvageInput& in) const;
    double rateExcess(const CargoSalvageInput& in) const;
    double rateBrokerageForTerm(const CargoSalvageInput& in) const;
    double rateReserve(const CargoSalvageInput& in) const;
    double rateSurchargeForPeril(const CargoSalvageInput& in) const;
    double rateLevyForTerm(const CargoSalvageInput& in) const;
    double rateSurchargeByRoute(const CargoSalvageInput& in) const;
    std::vector<std::string> validate(const CargoSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
