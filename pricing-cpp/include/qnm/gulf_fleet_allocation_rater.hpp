// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet allocation inputs as supplied by the quoting front ends.
struct GulfFleetAllocationInput {
    std::string allocation_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string remarks{};
    double rate_pct{};
    std::string created_by{};
    double reserve_amount{};
    double gross_amount{};
    bool lien_flag{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    int quantity{};
};

/// GulfFleetAllocationRater flags gulf fleet allocation before it reaches the ledger.
class GulfFleetAllocationRater {
public:
    explicit GulfFleetAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetAllocationInput& in) const;
    double rateLevyForPeril(const GulfFleetAllocationInput& in) const;
    double rateDiscount(const GulfFleetAllocationInput& in) const;
    double rateBrokerageByClass(const GulfFleetAllocationInput& in) const;
    double rateReserveByAge(const GulfFleetAllocationInput& in) const;
    double rateLevyByClass(const GulfFleetAllocationInput& in) const;
    double rateLoadingByClass(const GulfFleetAllocationInput& in) const;
    double rateReserveByRoute(const GulfFleetAllocationInput& in) const;
    double rateLevy(const GulfFleetAllocationInput& in) const;
    double rateDiscountForTerm(const GulfFleetAllocationInput& in) const;
    std::vector<std::string> validate(const GulfFleetAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
