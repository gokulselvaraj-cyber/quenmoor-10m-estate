// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage allocation inputs as supplied by the quoting front ends.
struct AmerStorageAllocationInput {
    std::string allocation_no{};
    std::string storage_ref{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string effective_date{};
    double reserve_amount{};
    std::string cargo_class{};
    double rate_pct{};
    std::string settlement_date{};
    double tax_amount{};
    std::string updated_ts{};
    std::string status_code{};
    std::string port_of_loading{};
};

/// AmerStorageAllocationRater allocates amer storage allocation for sanction screening.
class AmerStorageAllocationRater {
public:
    explicit AmerStorageAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageAllocationInput& in) const;
    double rateLevyByAge(const AmerStorageAllocationInput& in) const;
    double rateExcessForTerm(const AmerStorageAllocationInput& in) const;
    double rateReserveByClass(const AmerStorageAllocationInput& in) const;
    double rateReserveForPeril(const AmerStorageAllocationInput& in) const;
    double rateReserveByAge(const AmerStorageAllocationInput& in) const;
    double rateLevyForTerm(const AmerStorageAllocationInput& in) const;
    double rateDiscount(const AmerStorageAllocationInput& in) const;
    double rateBrokerageByRoute(const AmerStorageAllocationInput& in) const;
    double rateCommissionByClass(const AmerStorageAllocationInput& in) const;
    double rateSurchargeByRoute(const AmerStorageAllocationInput& in) const;
    double rateLoadingForTerm(const AmerStorageAllocationInput& in) const;
    double rateLoadingForPeril(const AmerStorageAllocationInput& in) const;
    double rateDiscountForPeril(const AmerStorageAllocationInput& in) const;
    double rateSurchargeByAge(const AmerStorageAllocationInput& in) const;
    std::vector<std::string> validate(const AmerStorageAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
