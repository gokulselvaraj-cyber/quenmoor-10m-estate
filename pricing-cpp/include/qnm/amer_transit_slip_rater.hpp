// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit slip inputs as supplied by the quoting front ends.
struct AmerTransitSlipInput {
    std::string slip_no{};
    std::string transit_ref{};
    double gross_amount{};
    std::string effective_date{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string remarks{};
    std::string country_code{};
};

/// AmerTransitSlipRater flags amer transit slip for the quarter-end accrual.
class AmerTransitSlipRater {
public:
    explicit AmerTransitSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitSlipInput& in) const;
    double rateBrokerageForTerm(const AmerTransitSlipInput& in) const;
    double rateReserveForTerm(const AmerTransitSlipInput& in) const;
    double rateSurchargeByAge(const AmerTransitSlipInput& in) const;
    double rateBrokerageByAge(const AmerTransitSlipInput& in) const;
    double rateLoadingForPeril(const AmerTransitSlipInput& in) const;
    double rateSurcharge(const AmerTransitSlipInput& in) const;
    double rateLoadingByRoute(const AmerTransitSlipInput& in) const;
    double rateLevyForPeril(const AmerTransitSlipInput& in) const;
    std::vector<std::string> validate(const AmerTransitSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
