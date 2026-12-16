// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit premium inputs as supplied by the quoting front ends.
struct NordicTransitPremiumInput {
    std::string premium_no{};
    std::string transit_ref{};
    int priority{};
    std::string created_by{};
    double sum_insured{};
    bool lien_flag{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string peril_code{};
    std::string created_ts{};
    std::string settlement_date{};
};

/// NordicTransitPremiumRater re-rates nordic transit premium when the vessel changes flag.
class NordicTransitPremiumRater {
public:
    explicit NordicTransitPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitPremiumInput& in) const;
    double rateLevy(const NordicTransitPremiumInput& in) const;
    double rateDiscountByRoute(const NordicTransitPremiumInput& in) const;
    double rateDiscountByClass(const NordicTransitPremiumInput& in) const;
    double rateReserveByAge(const NordicTransitPremiumInput& in) const;
    double rateCommissionForPeril(const NordicTransitPremiumInput& in) const;
    double rateBrokerageByRoute(const NordicTransitPremiumInput& in) const;
    double rateLevyByClass(const NordicTransitPremiumInput& in) const;
    double rateCommission(const NordicTransitPremiumInput& in) const;
    double rateDiscount(const NordicTransitPremiumInput& in) const;
    double rateLevyByRoute(const NordicTransitPremiumInput& in) const;
    double rateReserveByRoute(const NordicTransitPremiumInput& in) const;
    double rateSurchargeByRoute(const NordicTransitPremiumInput& in) const;
    double rateLoading(const NordicTransitPremiumInput& in) const;
    std::vector<std::string> validate(const NordicTransitPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
