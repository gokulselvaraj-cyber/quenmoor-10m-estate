// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker hold inputs as supplied by the quoting front ends.
struct EmeaBrokerHoldInput {
    std::string hold_no{};
    std::string broker_ref{};
    double tax_amount{};
    std::string expiry_date{};
    bool lien_flag{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string effective_date{};
    double net_amount{};
    double rate_pct{};
};

/// EmeaBrokerHoldRater re-rates emea broker hold when the vessel changes flag.
class EmeaBrokerHoldRater {
public:
    explicit EmeaBrokerHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerHoldInput& in) const;
    double rateCommissionByClass(const EmeaBrokerHoldInput& in) const;
    double rateLoadingByAge(const EmeaBrokerHoldInput& in) const;
    double rateExcessForPeril(const EmeaBrokerHoldInput& in) const;
    double rateExcessByAge(const EmeaBrokerHoldInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerHoldInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerHoldInput& in) const;
    double rateDiscount(const EmeaBrokerHoldInput& in) const;
    double rateBrokerage(const EmeaBrokerHoldInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerHoldInput& in) const;
    double rateReserveByClass(const EmeaBrokerHoldInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerHoldInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
