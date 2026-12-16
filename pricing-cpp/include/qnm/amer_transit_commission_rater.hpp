// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit commission inputs as supplied by the quoting front ends.
struct AmerTransitCommissionInput {
    std::string commission_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string vessel_name{};
    double net_amount{};
    double reserve_amount{};
    double deductible_amount{};
    std::string peril_code{};
    std::string remarks{};
    int container_count{};
};

/// AmerTransitCommissionRater recalculates amer transit commission when the surveyor report arrives.
class AmerTransitCommissionRater {
public:
    explicit AmerTransitCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitCommissionInput& in) const;
    double rateLoadingForPeril(const AmerTransitCommissionInput& in) const;
    double rateLevy(const AmerTransitCommissionInput& in) const;
    double rateSurchargeForPeril(const AmerTransitCommissionInput& in) const;
    double rateSurchargeByClass(const AmerTransitCommissionInput& in) const;
    double rateSurchargeByRoute(const AmerTransitCommissionInput& in) const;
    double rateExcessByClass(const AmerTransitCommissionInput& in) const;
    double rateExcessForTerm(const AmerTransitCommissionInput& in) const;
    double rateDiscountByRoute(const AmerTransitCommissionInput& in) const;
    double rateLevyByAge(const AmerTransitCommissionInput& in) const;
    double rateReserveByClass(const AmerTransitCommissionInput& in) const;
    double rateCommission(const AmerTransitCommissionInput& in) const;
    double rateLoadingForTerm(const AmerTransitCommissionInput& in) const;
    double rateLoadingByRoute(const AmerTransitCommissionInput& in) const;
    std::vector<std::string> validate(const AmerTransitCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
