// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo allocation inputs as supplied by the quoting front ends.
struct GulfCargoAllocationInput {
    std::string allocation_no{};
    std::string cargo_ref{};
    double net_amount{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string status_code{};
    std::string currency_code{};
    int line_count{};
    bool approved_flag{};
    std::string vessel_name{};
    int quantity{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string created_by{};
};

/// GulfCargoAllocationRater loads gulf cargo allocation so finance can reconcile.
class GulfCargoAllocationRater {
public:
    explicit GulfCargoAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoAllocationInput& in) const;
    double rateLoadingForTerm(const GulfCargoAllocationInput& in) const;
    double rateReserve(const GulfCargoAllocationInput& in) const;
    double rateLevyByAge(const GulfCargoAllocationInput& in) const;
    double rateCommission(const GulfCargoAllocationInput& in) const;
    double rateCommissionForPeril(const GulfCargoAllocationInput& in) const;
    std::vector<std::string> validate(const GulfCargoAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
