// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker binder inputs as supplied by the quoting front ends.
struct ApacBrokerBinderInput {
    std::string binder_no{};
    std::string broker_ref{};
    double tax_amount{};
    int quantity{};
    int line_count{};
    std::string contact_email{};
    double net_amount{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    int container_count{};
};

/// ApacBrokerBinderRater enriches apac broker binder before it reaches the ledger.
class ApacBrokerBinderRater {
public:
    explicit ApacBrokerBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerBinderInput& in) const;
    double rateSurcharge(const ApacBrokerBinderInput& in) const;
    double rateLevy(const ApacBrokerBinderInput& in) const;
    double rateLoadingByRoute(const ApacBrokerBinderInput& in) const;
    double rateCommission(const ApacBrokerBinderInput& in) const;
    double rateLoading(const ApacBrokerBinderInput& in) const;
    double rateExcess(const ApacBrokerBinderInput& in) const;
    std::vector<std::string> validate(const ApacBrokerBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
