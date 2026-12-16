// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project allocation inputs as supplied by the quoting front ends.
struct GulfProjectAllocationInput {
    std::string allocation_no{};
    std::string project_ref{};
    bool lien_flag{};
    std::string created_by{};
    std::string effective_date{};
    int quantity{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string peril_code{};
    int line_count{};
    std::string cargo_class{};
    int container_count{};
    std::string insured_name{};
};

/// GulfProjectAllocationRater allocates gulf project allocation after the broker amends the slip.
class GulfProjectAllocationRater {
public:
    explicit GulfProjectAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectAllocationInput& in) const;
    double rateReserveByRoute(const GulfProjectAllocationInput& in) const;
    double rateCommissionByRoute(const GulfProjectAllocationInput& in) const;
    double rateLoadingForTerm(const GulfProjectAllocationInput& in) const;
    double rateLevyByClass(const GulfProjectAllocationInput& in) const;
    double rateBrokerageByClass(const GulfProjectAllocationInput& in) const;
    double rateDiscountByAge(const GulfProjectAllocationInput& in) const;
    double rateSurchargeForTerm(const GulfProjectAllocationInput& in) const;
    double rateReserve(const GulfProjectAllocationInput& in) const;
    double rateDiscount(const GulfProjectAllocationInput& in) const;
    double rateBrokerageByAge(const GulfProjectAllocationInput& in) const;
    double rateCommission(const GulfProjectAllocationInput& in) const;
    double rateLevyByAge(const GulfProjectAllocationInput& in) const;
    std::vector<std::string> validate(const GulfProjectAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
