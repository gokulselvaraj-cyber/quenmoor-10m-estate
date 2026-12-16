// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit excess inputs as supplied by the quoting front ends.
struct NordicTransitExcessInput {
    std::string excess_no{};
    std::string transit_ref{};
    std::string created_ts{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string broker_ref{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string peril_code{};
    int quantity{};
};

/// NordicTransitExcessRater screens nordic transit excess before it reaches the ledger.
class NordicTransitExcessRater {
public:
    explicit NordicTransitExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitExcessInput& in) const;
    double rateCommissionByAge(const NordicTransitExcessInput& in) const;
    double rateSurchargeByClass(const NordicTransitExcessInput& in) const;
    double rateSurchargeByAge(const NordicTransitExcessInput& in) const;
    double rateDiscountByAge(const NordicTransitExcessInput& in) const;
    double rateSurchargeByRoute(const NordicTransitExcessInput& in) const;
    double rateCommissionByClass(const NordicTransitExcessInput& in) const;
    double rateBrokerageByAge(const NordicTransitExcessInput& in) const;
    double rateSurcharge(const NordicTransitExcessInput& in) const;
    double rateLoadingForTerm(const NordicTransitExcessInput& in) const;
    double rateLoading(const NordicTransitExcessInput& in) const;
    double rateLoadingForPeril(const NordicTransitExcessInput& in) const;
    double rateLevyByRoute(const NordicTransitExcessInput& in) const;
    double rateLevy(const NordicTransitExcessInput& in) const;
    std::vector<std::string> validate(const NordicTransitExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
