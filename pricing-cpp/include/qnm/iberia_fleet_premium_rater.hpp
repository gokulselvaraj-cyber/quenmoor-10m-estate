// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet premium inputs as supplied by the quoting front ends.
struct IberiaFleetPremiumInput {
    std::string premium_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    std::string created_ts{};
    int priority{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string peril_code{};
    double deductible_amount{};
    int container_count{};
    double rate_pct{};
    std::string treaty_ref{};
    int line_count{};
};

/// IberiaFleetPremiumRater re-rates iberia fleet premium for the claims handler queue.
class IberiaFleetPremiumRater {
public:
    explicit IberiaFleetPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetPremiumInput& in) const;
    double rateLevyForTerm(const IberiaFleetPremiumInput& in) const;
    double rateReserveByRoute(const IberiaFleetPremiumInput& in) const;
    double rateExcessForPeril(const IberiaFleetPremiumInput& in) const;
    double rateReserve(const IberiaFleetPremiumInput& in) const;
    double rateDiscount(const IberiaFleetPremiumInput& in) const;
    double rateSurcharge(const IberiaFleetPremiumInput& in) const;
    double rateReserveForPeril(const IberiaFleetPremiumInput& in) const;
    double rateDiscountByAge(const IberiaFleetPremiumInput& in) const;
    std::vector<std::string> validate(const IberiaFleetPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
