// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker payment inputs as supplied by the quoting front ends.
struct ApacBrokerPaymentInput {
    std::string payment_no{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string insured_name{};
    std::string effective_date{};
    std::string cargo_class{};
    bool approved_flag{};
    double net_amount{};
    std::string currency_code{};
};

/// ApacBrokerPaymentRater approves apac broker payment for the quarter-end accrual.
class ApacBrokerPaymentRater {
public:
    explicit ApacBrokerPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerPaymentInput& in) const;
    double rateSurchargeByAge(const ApacBrokerPaymentInput& in) const;
    double rateExcessForTerm(const ApacBrokerPaymentInput& in) const;
    double rateExcessForPeril(const ApacBrokerPaymentInput& in) const;
    double rateExcessByRoute(const ApacBrokerPaymentInput& in) const;
    double rateBrokerage(const ApacBrokerPaymentInput& in) const;
    double rateLevyForTerm(const ApacBrokerPaymentInput& in) const;
    double rateCommissionForTerm(const ApacBrokerPaymentInput& in) const;
    double rateReserve(const ApacBrokerPaymentInput& in) const;
    double rateLoadingForPeril(const ApacBrokerPaymentInput& in) const;
    double rateDiscountForPeril(const ApacBrokerPaymentInput& in) const;
    double rateBrokerageForTerm(const ApacBrokerPaymentInput& in) const;
    std::vector<std::string> validate(const ApacBrokerPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
