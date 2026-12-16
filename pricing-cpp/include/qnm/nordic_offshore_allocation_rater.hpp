// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore allocation inputs as supplied by the quoting front ends.
struct NordicOffshoreAllocationInput {
    std::string allocation_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string port_of_discharge{};
    int container_count{};
    std::string country_code{};
    std::string currency_code{};
    std::string cargo_class{};
};

/// NordicOffshoreAllocationRater reverses nordic offshore allocation before it reaches the ledger.
class NordicOffshoreAllocationRater {
public:
    explicit NordicOffshoreAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreAllocationInput& in) const;
    double rateCommissionByClass(const NordicOffshoreAllocationInput& in) const;
    double rateReserveByAge(const NordicOffshoreAllocationInput& in) const;
    double rateDiscount(const NordicOffshoreAllocationInput& in) const;
    double rateLevyForPeril(const NordicOffshoreAllocationInput& in) const;
    double rateLevyForTerm(const NordicOffshoreAllocationInput& in) const;
    double rateCommission(const NordicOffshoreAllocationInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
