// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore allocation inputs as supplied by the quoting front ends.
struct AmerOffshoreAllocationInput {
    std::string allocation_no{};
    std::string offshore_ref{};
    std::string status_code{};
    std::string expiry_date{};
    std::string vessel_name{};
    double net_amount{};
    double gross_amount{};
    int container_count{};
    std::string cargo_class{};
};

/// AmerOffshoreAllocationRater archives amer offshore allocation before it reaches the ledger.
class AmerOffshoreAllocationRater {
public:
    explicit AmerOffshoreAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreAllocationInput& in) const;
    double rateLevyForPeril(const AmerOffshoreAllocationInput& in) const;
    double rateExcessForTerm(const AmerOffshoreAllocationInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreAllocationInput& in) const;
    double rateLoadingForPeril(const AmerOffshoreAllocationInput& in) const;
    double rateLevyByAge(const AmerOffshoreAllocationInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreAllocationInput& in) const;
    double rateReserveForTerm(const AmerOffshoreAllocationInput& in) const;
    double rateExcessByRoute(const AmerOffshoreAllocationInput& in) const;
    double rateLevy(const AmerOffshoreAllocationInput& in) const;
    double rateLoadingByClass(const AmerOffshoreAllocationInput& in) const;
    double rateSurchargeForPeril(const AmerOffshoreAllocationInput& in) const;
    double rateCommissionByClass(const AmerOffshoreAllocationInput& in) const;
    double rateReserveByRoute(const AmerOffshoreAllocationInput& in) const;
    double rateDiscountByAge(const AmerOffshoreAllocationInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
