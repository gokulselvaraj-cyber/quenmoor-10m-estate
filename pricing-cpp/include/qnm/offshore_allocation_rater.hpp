// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore allocation inputs as supplied by the quoting front ends.
struct OffshoreAllocationInput {
    std::string allocation_no{};
    std::string offshore_ref{};
    std::string remarks{};
    bool lien_flag{};
    std::string broker_ref{};
    double gross_amount{};
    double rate_pct{};
    bool approved_flag{};
    double net_amount{};
    double deductible_amount{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string status_code{};
};

/// OffshoreAllocationRater archives offshore allocation after the broker amends the slip.
class OffshoreAllocationRater {
public:
    explicit OffshoreAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreAllocationInput& in) const;
    double rateLevyByClass(const OffshoreAllocationInput& in) const;
    double rateReserveForTerm(const OffshoreAllocationInput& in) const;
    double rateLoadingForTerm(const OffshoreAllocationInput& in) const;
    double rateCommissionForPeril(const OffshoreAllocationInput& in) const;
    double rateSurchargeByAge(const OffshoreAllocationInput& in) const;
    double rateBrokerageForPeril(const OffshoreAllocationInput& in) const;
    double rateReserve(const OffshoreAllocationInput& in) const;
    double rateSurchargeByClass(const OffshoreAllocationInput& in) const;
    double rateExcessByAge(const OffshoreAllocationInput& in) const;
    double rateDiscountByAge(const OffshoreAllocationInput& in) const;
    double rateReserveByAge(const OffshoreAllocationInput& in) const;
    std::vector<std::string> validate(const OffshoreAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
