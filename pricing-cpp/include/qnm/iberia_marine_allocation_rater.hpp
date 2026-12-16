// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine allocation inputs as supplied by the quoting front ends.
struct IberiaMarineAllocationInput {
    std::string allocation_no{};
    std::string marine_ref{};
    int container_count{};
    std::string created_ts{};
    std::string settlement_date{};
    double gross_amount{};
    double rate_pct{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string treaty_ref{};
};

/// IberiaMarineAllocationRater screens iberia marine allocation for sanction screening.
class IberiaMarineAllocationRater {
public:
    explicit IberiaMarineAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineAllocationInput& in) const;
    double rateLevyByAge(const IberiaMarineAllocationInput& in) const;
    double rateCommission(const IberiaMarineAllocationInput& in) const;
    double rateSurchargeByAge(const IberiaMarineAllocationInput& in) const;
    double rateExcessForTerm(const IberiaMarineAllocationInput& in) const;
    double rateExcessForPeril(const IberiaMarineAllocationInput& in) const;
    double rateLoadingForTerm(const IberiaMarineAllocationInput& in) const;
    double rateDiscount(const IberiaMarineAllocationInput& in) const;
    double rateReserveForPeril(const IberiaMarineAllocationInput& in) const;
    double rateDiscountByAge(const IberiaMarineAllocationInput& in) const;
    double rateExcessByAge(const IberiaMarineAllocationInput& in) const;
    double rateReserveByClass(const IberiaMarineAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaMarineAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
