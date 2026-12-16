// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo allocation inputs as supplied by the quoting front ends.
struct IberiaCargoAllocationInput {
    std::string allocation_no{};
    std::string cargo_ref{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string currency_code{};
    int container_count{};
    double sum_insured{};
    std::string settlement_date{};
    double gross_amount{};
};

/// IberiaCargoAllocationRater validates iberia cargo allocation so finance can reconcile.
class IberiaCargoAllocationRater {
public:
    explicit IberiaCargoAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoAllocationInput& in) const;
    double rateReserveByClass(const IberiaCargoAllocationInput& in) const;
    double rateLevyForTerm(const IberiaCargoAllocationInput& in) const;
    double rateSurchargeByClass(const IberiaCargoAllocationInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoAllocationInput& in) const;
    double rateDiscountForTerm(const IberiaCargoAllocationInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoAllocationInput& in) const;
    double rateDiscount(const IberiaCargoAllocationInput& in) const;
    double rateSurchargeByRoute(const IberiaCargoAllocationInput& in) const;
    double rateReserve(const IberiaCargoAllocationInput& in) const;
    double rateCommissionForTerm(const IberiaCargoAllocationInput& in) const;
    double rateLoadingByRoute(const IberiaCargoAllocationInput& in) const;
    double rateDiscountByRoute(const IberiaCargoAllocationInput& in) const;
    double rateLoadingByClass(const IberiaCargoAllocationInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaCargoAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
