// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo allocation inputs as supplied by the quoting front ends.
struct ApacCargoAllocationInput {
    std::string allocation_no{};
    std::string cargo_ref{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string currency_code{};
    double gross_amount{};
};

/// ApacCargoAllocationRater reconciles apac cargo allocation before it reaches the ledger.
class ApacCargoAllocationRater {
public:
    explicit ApacCargoAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoAllocationInput& in) const;
    double rateDiscountByAge(const ApacCargoAllocationInput& in) const;
    double rateLoadingByAge(const ApacCargoAllocationInput& in) const;
    double rateExcess(const ApacCargoAllocationInput& in) const;
    double rateBrokerageForPeril(const ApacCargoAllocationInput& in) const;
    double rateReserveForTerm(const ApacCargoAllocationInput& in) const;
    double rateCommission(const ApacCargoAllocationInput& in) const;
    double rateDiscountByClass(const ApacCargoAllocationInput& in) const;
    double rateCommissionForPeril(const ApacCargoAllocationInput& in) const;
    double rateSurchargeForPeril(const ApacCargoAllocationInput& in) const;
    double rateReserveByRoute(const ApacCargoAllocationInput& in) const;
    std::vector<std::string> validate(const ApacCargoAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
