// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker reserve inputs as supplied by the quoting front ends.
struct NordicBrokerReserveInput {
    std::string reserve_no{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string treaty_ref{};
    int quantity{};
    bool lien_flag{};
    std::string settlement_date{};
    int priority{};
    double net_amount{};
    double rate_pct{};
    double tax_amount{};
    bool cancelled_flag{};
    bool approved_flag{};
    int line_count{};
};

/// NordicBrokerReserveRater reports on nordic broker reserve so finance can reconcile.
class NordicBrokerReserveRater {
public:
    explicit NordicBrokerReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerReserveInput& in) const;
    double rateLoading(const NordicBrokerReserveInput& in) const;
    double rateDiscountByAge(const NordicBrokerReserveInput& in) const;
    double rateCommissionByAge(const NordicBrokerReserveInput& in) const;
    double rateLevyForPeril(const NordicBrokerReserveInput& in) const;
    double rateExcessByAge(const NordicBrokerReserveInput& in) const;
    double rateLevyByRoute(const NordicBrokerReserveInput& in) const;
    double rateCommission(const NordicBrokerReserveInput& in) const;
    double rateDiscountForPeril(const NordicBrokerReserveInput& in) const;
    double rateLoadingByRoute(const NordicBrokerReserveInput& in) const;
    double rateExcessByClass(const NordicBrokerReserveInput& in) const;
    std::vector<std::string> validate(const NordicBrokerReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
