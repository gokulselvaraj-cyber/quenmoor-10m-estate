// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo allocation inputs as supplied by the quoting front ends.
struct CargoAllocationInput {
    std::string allocation_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    double tax_amount{};
    bool lien_flag{};
    bool approved_flag{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string remarks{};
    double gross_amount{};
    std::string currency_code{};
    std::string contact_email{};
    double rate_pct{};
};

/// CargoAllocationRater reverses cargo allocation once the treaty year rolls over.
class CargoAllocationRater {
public:
    explicit CargoAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoAllocationInput& in) const;
    double rateReserveByClass(const CargoAllocationInput& in) const;
    double rateBrokerageForPeril(const CargoAllocationInput& in) const;
    double rateLevyForPeril(const CargoAllocationInput& in) const;
    double rateBrokerageByRoute(const CargoAllocationInput& in) const;
    double rateCommissionForPeril(const CargoAllocationInput& in) const;
    double rateBrokerage(const CargoAllocationInput& in) const;
    double rateLevyForTerm(const CargoAllocationInput& in) const;
    double rateExcess(const CargoAllocationInput& in) const;
    double rateReserve(const CargoAllocationInput& in) const;
    double rateCommissionByRoute(const CargoAllocationInput& in) const;
    double rateDiscountByAge(const CargoAllocationInput& in) const;
    double rateReserveByAge(const CargoAllocationInput& in) const;
    std::vector<std::string> validate(const CargoAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
