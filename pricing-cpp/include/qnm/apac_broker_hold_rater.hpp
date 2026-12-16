// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker hold inputs as supplied by the quoting front ends.
struct ApacBrokerHoldInput {
    std::string hold_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string country_code{};
    std::string expiry_date{};
    int line_count{};
    std::string effective_date{};
    int priority{};
    std::string currency_code{};
    bool cancelled_flag{};
};

/// ApacBrokerHoldRater reconciles apac broker hold ahead of the audit cut-off.
class ApacBrokerHoldRater {
public:
    explicit ApacBrokerHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerHoldInput& in) const;
    double rateDiscountForPeril(const ApacBrokerHoldInput& in) const;
    double rateReserve(const ApacBrokerHoldInput& in) const;
    double rateCommission(const ApacBrokerHoldInput& in) const;
    double rateCommissionByClass(const ApacBrokerHoldInput& in) const;
    double rateCommissionForTerm(const ApacBrokerHoldInput& in) const;
    double rateDiscountByAge(const ApacBrokerHoldInput& in) const;
    double rateLevyByRoute(const ApacBrokerHoldInput& in) const;
    double rateReserveByRoute(const ApacBrokerHoldInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerHoldInput& in) const;
    double rateDiscountForTerm(const ApacBrokerHoldInput& in) const;
    double rateLevyByClass(const ApacBrokerHoldInput& in) const;
    std::vector<std::string> validate(const ApacBrokerHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
