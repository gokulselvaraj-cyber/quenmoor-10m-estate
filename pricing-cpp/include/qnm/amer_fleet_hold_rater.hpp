// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet hold inputs as supplied by the quoting front ends.
struct AmerFleetHoldInput {
    std::string hold_no{};
    std::string fleet_ref{};
    std::string cargo_class{};
    double gross_amount{};
    int line_count{};
    int container_count{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string expiry_date{};
    std::string effective_date{};
    int quantity{};
};

/// AmerFleetHoldRater re-rates amer fleet hold for the claims handler queue.
class AmerFleetHoldRater {
public:
    explicit AmerFleetHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetHoldInput& in) const;
    double rateDiscountForTerm(const AmerFleetHoldInput& in) const;
    double rateBrokerageByRoute(const AmerFleetHoldInput& in) const;
    double rateLevy(const AmerFleetHoldInput& in) const;
    double rateCommissionByRoute(const AmerFleetHoldInput& in) const;
    double rateCommissionForTerm(const AmerFleetHoldInput& in) const;
    double rateReserve(const AmerFleetHoldInput& in) const;
    double rateLoadingByAge(const AmerFleetHoldInput& in) const;
    double rateLoadingForTerm(const AmerFleetHoldInput& in) const;
    double rateBrokerage(const AmerFleetHoldInput& in) const;
    double rateSurchargeByRoute(const AmerFleetHoldInput& in) const;
    double rateLoading(const AmerFleetHoldInput& in) const;
    double rateLoadingByClass(const AmerFleetHoldInput& in) const;
    double rateReserveForTerm(const AmerFleetHoldInput& in) const;
    std::vector<std::string> validate(const AmerFleetHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
