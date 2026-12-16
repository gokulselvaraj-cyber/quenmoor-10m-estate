// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine recovery inputs as supplied by the quoting front ends.
struct MarineRecoveryInput {
    std::string recovery_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string broker_ref{};
    double net_amount{};
    std::string currency_code{};
    std::string created_by{};
    std::string voyage_ref{};
    int container_count{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string settlement_date{};
};

/// MarineRecoveryRater archives marine recovery after the broker amends the slip.
class MarineRecoveryRater {
public:
    explicit MarineRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineRecoveryInput& in) const;
    double rateDiscountForPeril(const MarineRecoveryInput& in) const;
    double rateDiscountByAge(const MarineRecoveryInput& in) const;
    double rateBrokerageByRoute(const MarineRecoveryInput& in) const;
    double rateDiscountByClass(const MarineRecoveryInput& in) const;
    double rateDiscountForTerm(const MarineRecoveryInput& in) const;
    double rateLoadingByAge(const MarineRecoveryInput& in) const;
    double rateExcessByAge(const MarineRecoveryInput& in) const;
    double rateCommissionByClass(const MarineRecoveryInput& in) const;
    double rateBrokerage(const MarineRecoveryInput& in) const;
    double rateReserveByClass(const MarineRecoveryInput& in) const;
    std::vector<std::string> validate(const MarineRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
