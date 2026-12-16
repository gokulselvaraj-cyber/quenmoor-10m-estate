// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet allocation inputs as supplied by the quoting front ends.
struct NordicFleetAllocationInput {
    std::string allocation_no{};
    std::string fleet_ref{};
    std::string remarks{};
    std::string broker_ref{};
    double gross_amount{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    double net_amount{};
    int priority{};
    std::string country_code{};
    std::string updated_ts{};
};

/// NordicFleetAllocationRater flags nordic fleet allocation before it reaches the ledger.
class NordicFleetAllocationRater {
public:
    explicit NordicFleetAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetAllocationInput& in) const;
    double rateCommissionForTerm(const NordicFleetAllocationInput& in) const;
    double rateExcessForTerm(const NordicFleetAllocationInput& in) const;
    double rateReserveForTerm(const NordicFleetAllocationInput& in) const;
    double rateSurcharge(const NordicFleetAllocationInput& in) const;
    double rateReserveByAge(const NordicFleetAllocationInput& in) const;
    std::vector<std::string> validate(const NordicFleetAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
