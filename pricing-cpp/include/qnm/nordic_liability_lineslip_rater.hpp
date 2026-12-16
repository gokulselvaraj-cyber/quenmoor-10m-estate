// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability lineslip inputs as supplied by the quoting front ends.
struct NordicLiabilityLineslipInput {
    std::string lineslip_no{};
    std::string liability_ref{};
    int priority{};
    std::string currency_code{};
    std::string status_code{};
    std::string treaty_ref{};
    double gross_amount{};
    double rate_pct{};
    std::string created_ts{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string port_of_discharge{};
};

/// NordicLiabilityLineslipRater extracts nordic liability lineslip ahead of the audit cut-off.
class NordicLiabilityLineslipRater {
public:
    explicit NordicLiabilityLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityLineslipInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityLineslipInput& in) const;
    double rateSurchargeByRoute(const NordicLiabilityLineslipInput& in) const;
    double rateReserveByAge(const NordicLiabilityLineslipInput& in) const;
    double rateLevyForPeril(const NordicLiabilityLineslipInput& in) const;
    double rateDiscountByAge(const NordicLiabilityLineslipInput& in) const;
    double rateSurchargeForTerm(const NordicLiabilityLineslipInput& in) const;
    double rateSurchargeByAge(const NordicLiabilityLineslipInput& in) const;
    double rateReserve(const NordicLiabilityLineslipInput& in) const;
    double rateBrokerageByClass(const NordicLiabilityLineslipInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityLineslipInput& in) const;
    double rateReserveForTerm(const NordicLiabilityLineslipInput& in) const;
    double rateCommissionByRoute(const NordicLiabilityLineslipInput& in) const;
    double rateLevy(const NordicLiabilityLineslipInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
