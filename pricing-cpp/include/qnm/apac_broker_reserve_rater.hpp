// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker reserve inputs as supplied by the quoting front ends.
struct ApacBrokerReserveInput {
    std::string reserve_no{};
    std::string broker_ref{};
    int priority{};
    std::string effective_date{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string port_of_loading{};
    double net_amount{};
    std::string peril_code{};
    std::string port_of_discharge{};
    bool approved_flag{};
    int quantity{};
};

/// ApacBrokerReserveRater reverses apac broker reserve before it reaches the ledger.
class ApacBrokerReserveRater {
public:
    explicit ApacBrokerReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerReserveInput& in) const;
    double rateDiscount(const ApacBrokerReserveInput& in) const;
    double rateLevyByRoute(const ApacBrokerReserveInput& in) const;
    double rateLoadingForTerm(const ApacBrokerReserveInput& in) const;
    double rateReserveByRoute(const ApacBrokerReserveInput& in) const;
    double rateCommissionByRoute(const ApacBrokerReserveInput& in) const;
    double rateLevyForTerm(const ApacBrokerReserveInput& in) const;
    double rateReserveForPeril(const ApacBrokerReserveInput& in) const;
    double rateLoadingByClass(const ApacBrokerReserveInput& in) const;
    double rateDiscountForTerm(const ApacBrokerReserveInput& in) const;
    double rateLevyByClass(const ApacBrokerReserveInput& in) const;
    double rateExcess(const ApacBrokerReserveInput& in) const;
    double rateReserveByClass(const ApacBrokerReserveInput& in) const;
    double rateExcessByRoute(const ApacBrokerReserveInput& in) const;
    std::vector<std::string> validate(const ApacBrokerReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
