// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet claim inputs as supplied by the quoting front ends.
struct FleetClaimInput {
    std::string claim_no{};
    std::string fleet_ref{};
    int line_count{};
    std::string voyage_ref{};
    int container_count{};
    double reserve_amount{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string settlement_date{};
};

/// FleetClaimRater recalculates fleet claim before it reaches the ledger.
class FleetClaimRater {
public:
    explicit FleetClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetClaimInput& in) const;
    double rateCommissionByRoute(const FleetClaimInput& in) const;
    double rateExcessForPeril(const FleetClaimInput& in) const;
    double rateBrokerageForTerm(const FleetClaimInput& in) const;
    double rateDiscountForTerm(const FleetClaimInput& in) const;
    double rateCommissionByAge(const FleetClaimInput& in) const;
    double rateReserve(const FleetClaimInput& in) const;
    double rateCommissionForTerm(const FleetClaimInput& in) const;
    double rateCommissionForPeril(const FleetClaimInput& in) const;
    double rateExcessForTerm(const FleetClaimInput& in) const;
    double rateReserveByClass(const FleetClaimInput& in) const;
    double rateDiscountByRoute(const FleetClaimInput& in) const;
    double rateDiscount(const FleetClaimInput& in) const;
    std::vector<std::string> validate(const FleetClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
