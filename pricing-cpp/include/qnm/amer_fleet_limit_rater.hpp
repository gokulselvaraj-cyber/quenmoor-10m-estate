// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet limit inputs as supplied by the quoting front ends.
struct AmerFleetLimitInput {
    std::string limit_no{};
    std::string fleet_ref{};
    double net_amount{};
    std::string voyage_ref{};
    std::string expiry_date{};
    double sum_insured{};
    std::string settlement_date{};
    std::string created_by{};
    double gross_amount{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string remarks{};
};

/// AmerFleetLimitRater reverses amer fleet limit before it reaches the ledger.
class AmerFleetLimitRater {
public:
    explicit AmerFleetLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetLimitInput& in) const;
    double rateReserveForPeril(const AmerFleetLimitInput& in) const;
    double rateBrokerageForPeril(const AmerFleetLimitInput& in) const;
    double rateExcessByRoute(const AmerFleetLimitInput& in) const;
    double rateDiscountForTerm(const AmerFleetLimitInput& in) const;
    double rateExcessByClass(const AmerFleetLimitInput& in) const;
    double rateDiscountByAge(const AmerFleetLimitInput& in) const;
    double rateBrokerageByAge(const AmerFleetLimitInput& in) const;
    double rateLoadingForPeril(const AmerFleetLimitInput& in) const;
    double rateCommissionForTerm(const AmerFleetLimitInput& in) const;
    double rateDiscount(const AmerFleetLimitInput& in) const;
    double rateLevyByRoute(const AmerFleetLimitInput& in) const;
    double rateBrokerageByClass(const AmerFleetLimitInput& in) const;
    std::vector<std::string> validate(const AmerFleetLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
