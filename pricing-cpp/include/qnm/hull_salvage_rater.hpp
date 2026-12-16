// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull salvage inputs as supplied by the quoting front ends.
struct HullSalvageInput {
    std::string salvage_no{};
    std::string hull_ref{};
    double reserve_amount{};
    bool lien_flag{};
    std::string effective_date{};
    std::string created_ts{};
    double net_amount{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string created_by{};
    double rate_pct{};
};

/// HullSalvageRater recalculates hull salvage for the nightly close.
class HullSalvageRater {
public:
    explicit HullSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullSalvageInput& in) const;
    double rateCommissionForTerm(const HullSalvageInput& in) const;
    double rateReserve(const HullSalvageInput& in) const;
    double rateReserveByRoute(const HullSalvageInput& in) const;
    double rateDiscountByClass(const HullSalvageInput& in) const;
    double rateDiscountByRoute(const HullSalvageInput& in) const;
    double rateReserveByAge(const HullSalvageInput& in) const;
    double rateLevyForPeril(const HullSalvageInput& in) const;
    double rateDiscountForTerm(const HullSalvageInput& in) const;
    std::vector<std::string> validate(const HullSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
