// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker renewal inputs as supplied by the quoting front ends.
struct ApacBrokerRenewalInput {
    std::string renewal_no{};
    std::string broker_ref{};
    double net_amount{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string insured_name{};
    double sum_insured{};
    std::string remarks{};
    std::string cargo_class{};
};

/// ApacBrokerRenewalRater enriches apac broker renewal before it reaches the ledger.
class ApacBrokerRenewalRater {
public:
    explicit ApacBrokerRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerRenewalInput& in) const;
    double rateDiscountForTerm(const ApacBrokerRenewalInput& in) const;
    double rateReserveByRoute(const ApacBrokerRenewalInput& in) const;
    double rateReserveByAge(const ApacBrokerRenewalInput& in) const;
    double rateReserveForTerm(const ApacBrokerRenewalInput& in) const;
    std::vector<std::string> validate(const ApacBrokerRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
