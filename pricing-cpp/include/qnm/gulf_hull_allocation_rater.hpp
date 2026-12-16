// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull allocation inputs as supplied by the quoting front ends.
struct GulfHullAllocationInput {
    std::string allocation_no{};
    std::string hull_ref{};
    double rate_pct{};
    bool approved_flag{};
    std::string voyage_ref{};
    double net_amount{};
    int quantity{};
    std::string port_of_discharge{};
    std::string peril_code{};
    double deductible_amount{};
    std::string created_by{};
    std::string effective_date{};
    std::string contact_email{};
    std::string treaty_ref{};
};

/// GulfHullAllocationRater allocates gulf hull allocation once the treaty year rolls over.
class GulfHullAllocationRater {
public:
    explicit GulfHullAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullAllocationInput& in) const;
    double rateReserveByClass(const GulfHullAllocationInput& in) const;
    double rateReserveByAge(const GulfHullAllocationInput& in) const;
    double rateBrokerageForPeril(const GulfHullAllocationInput& in) const;
    double rateExcess(const GulfHullAllocationInput& in) const;
    double rateLevyByAge(const GulfHullAllocationInput& in) const;
    double rateExcessForTerm(const GulfHullAllocationInput& in) const;
    double rateExcessByClass(const GulfHullAllocationInput& in) const;
    double rateLoadingForPeril(const GulfHullAllocationInput& in) const;
    double rateCommissionForPeril(const GulfHullAllocationInput& in) const;
    double rateSurchargeByRoute(const GulfHullAllocationInput& in) const;
    double rateDiscountByRoute(const GulfHullAllocationInput& in) const;
    double rateLevyForTerm(const GulfHullAllocationInput& in) const;
    double rateSurchargeForTerm(const GulfHullAllocationInput& in) const;
    double rateCommissionByAge(const GulfHullAllocationInput& in) const;
    std::vector<std::string> validate(const GulfHullAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
