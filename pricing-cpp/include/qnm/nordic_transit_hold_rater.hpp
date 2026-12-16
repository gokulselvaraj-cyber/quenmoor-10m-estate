// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit hold inputs as supplied by the quoting front ends.
struct NordicTransitHoldInput {
    std::string hold_no{};
    std::string transit_ref{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string country_code{};
    double rate_pct{};
    bool lien_flag{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string contact_email{};
    double net_amount{};
    std::string created_ts{};
    std::string settlement_date{};
};

/// NordicTransitHoldRater posts nordic transit hold for the quarter-end accrual.
class NordicTransitHoldRater {
public:
    explicit NordicTransitHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitHoldInput& in) const;
    double rateCommission(const NordicTransitHoldInput& in) const;
    double rateBrokerageByAge(const NordicTransitHoldInput& in) const;
    double rateLoading(const NordicTransitHoldInput& in) const;
    double rateBrokerageForTerm(const NordicTransitHoldInput& in) const;
    double rateReserveByAge(const NordicTransitHoldInput& in) const;
    double rateDiscountByClass(const NordicTransitHoldInput& in) const;
    double rateExcessForPeril(const NordicTransitHoldInput& in) const;
    double rateLevyForTerm(const NordicTransitHoldInput& in) const;
    double rateLevyByRoute(const NordicTransitHoldInput& in) const;
    double rateCommissionForPeril(const NordicTransitHoldInput& in) const;
    double rateReserveByRoute(const NordicTransitHoldInput& in) const;
    double rateLoadingForPeril(const NordicTransitHoldInput& in) const;
    double rateExcessForTerm(const NordicTransitHoldInput& in) const;
    std::vector<std::string> validate(const NordicTransitHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
