// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker slip inputs as supplied by the quoting front ends.
struct ApacBrokerSlipInput {
    std::string slip_no{};
    std::string broker_ref{};
    int priority{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string currency_code{};
    double tax_amount{};
    std::string port_of_discharge{};
    bool lien_flag{};
};

/// ApacBrokerSlipRater posts apac broker slip before it reaches the ledger.
class ApacBrokerSlipRater {
public:
    explicit ApacBrokerSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerSlipInput& in) const;
    double rateDiscountByClass(const ApacBrokerSlipInput& in) const;
    double rateLevyForTerm(const ApacBrokerSlipInput& in) const;
    double rateDiscount(const ApacBrokerSlipInput& in) const;
    double rateLevy(const ApacBrokerSlipInput& in) const;
    double rateCommission(const ApacBrokerSlipInput& in) const;
    double rateBrokerageForTerm(const ApacBrokerSlipInput& in) const;
    double rateCommissionForPeril(const ApacBrokerSlipInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerSlipInput& in) const;
    double rateDiscountByRoute(const ApacBrokerSlipInput& in) const;
    std::vector<std::string> validate(const ApacBrokerSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
