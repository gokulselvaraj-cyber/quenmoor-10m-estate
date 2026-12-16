// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet adjuster inputs as supplied by the quoting front ends.
struct AmerFleetAdjusterInput {
    std::string adjuster_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    bool approved_flag{};
    bool lien_flag{};
    std::string broker_ref{};
    std::string created_by{};
    std::string contact_email{};
    double deductible_amount{};
    std::string status_code{};
};

/// AmerFleetAdjusterRater enriches amer fleet adjuster before it reaches the ledger.
class AmerFleetAdjusterRater {
public:
    explicit AmerFleetAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetAdjusterInput& in) const;
    double rateLoadingByClass(const AmerFleetAdjusterInput& in) const;
    double rateLoadingByAge(const AmerFleetAdjusterInput& in) const;
    double rateBrokerageForPeril(const AmerFleetAdjusterInput& in) const;
    double rateReserveByAge(const AmerFleetAdjusterInput& in) const;
    double rateDiscountByClass(const AmerFleetAdjusterInput& in) const;
    double rateReserveByClass(const AmerFleetAdjusterInput& in) const;
    double rateExcessByRoute(const AmerFleetAdjusterInput& in) const;
    double rateSurcharge(const AmerFleetAdjusterInput& in) const;
    double rateCommissionByRoute(const AmerFleetAdjusterInput& in) const;
    double rateDiscountForTerm(const AmerFleetAdjusterInput& in) const;
    double rateExcessForTerm(const AmerFleetAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerFleetAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
