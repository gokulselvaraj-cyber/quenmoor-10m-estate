// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore allocation inputs as supplied by the quoting front ends.
struct IberiaOffshoreAllocationInput {
    std::string allocation_no{};
    std::string offshore_ref{};
    bool cancelled_flag{};
    bool lien_flag{};
    double sum_insured{};
    std::string vessel_name{};
    std::string created_by{};
    int line_count{};
    double net_amount{};
    std::string treaty_ref{};
};

/// IberiaOffshoreAllocationRater re-rates iberia offshore allocation for the quarter-end accrual.
class IberiaOffshoreAllocationRater {
public:
    explicit IberiaOffshoreAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreAllocationInput& in) const;
    double rateExcessForPeril(const IberiaOffshoreAllocationInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreAllocationInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreAllocationInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreAllocationInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreAllocationInput& in) const;
    double rateExcessByAge(const IberiaOffshoreAllocationInput& in) const;
    double rateReserveByClass(const IberiaOffshoreAllocationInput& in) const;
    double rateLoading(const IberiaOffshoreAllocationInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreAllocationInput& in) const;
    double rateLevyByAge(const IberiaOffshoreAllocationInput& in) const;
    double rateLevyByClass(const IberiaOffshoreAllocationInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
