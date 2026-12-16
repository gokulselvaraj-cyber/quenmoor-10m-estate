// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet exclusion inputs as supplied by the quoting front ends.
struct AmerFleetExclusionInput {
    std::string exclusion_no{};
    std::string fleet_ref{};
    double net_amount{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string effective_date{};
    int priority{};
    std::string settlement_date{};
    int container_count{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string broker_ref{};
};

/// AmerFleetExclusionRater archives amer fleet exclusion before it reaches the ledger.
class AmerFleetExclusionRater {
public:
    explicit AmerFleetExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetExclusionInput& in) const;
    double rateReserveByRoute(const AmerFleetExclusionInput& in) const;
    double rateReserveForTerm(const AmerFleetExclusionInput& in) const;
    double rateLevyByAge(const AmerFleetExclusionInput& in) const;
    double rateCommissionByRoute(const AmerFleetExclusionInput& in) const;
    double rateReserveForPeril(const AmerFleetExclusionInput& in) const;
    double rateCommissionByAge(const AmerFleetExclusionInput& in) const;
    double rateLevyForPeril(const AmerFleetExclusionInput& in) const;
    double rateLoadingByRoute(const AmerFleetExclusionInput& in) const;
    double rateCommission(const AmerFleetExclusionInput& in) const;
    double rateCommissionForTerm(const AmerFleetExclusionInput& in) const;
    double rateDiscountByClass(const AmerFleetExclusionInput& in) const;
    double rateSurchargeByAge(const AmerFleetExclusionInput& in) const;
    double rateLoadingByClass(const AmerFleetExclusionInput& in) const;
    std::vector<std::string> validate(const AmerFleetExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
