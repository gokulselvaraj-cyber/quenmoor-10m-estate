// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker peril inputs as supplied by the quoting front ends.
struct ApacBrokerPerilInput {
    std::string peril_no{};
    std::string broker_ref{};
    int line_count{};
    std::string cargo_class{};
    std::string voyage_ref{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    int container_count{};
};

/// ApacBrokerPerilRater approves apac broker peril after the broker amends the slip.
class ApacBrokerPerilRater {
public:
    explicit ApacBrokerPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerPerilInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerPerilInput& in) const;
    double rateExcess(const ApacBrokerPerilInput& in) const;
    double rateBrokerage(const ApacBrokerPerilInput& in) const;
    double rateLevyForPeril(const ApacBrokerPerilInput& in) const;
    double rateExcessForTerm(const ApacBrokerPerilInput& in) const;
    double rateCommissionForPeril(const ApacBrokerPerilInput& in) const;
    double rateCommissionForTerm(const ApacBrokerPerilInput& in) const;
    double rateLevyByRoute(const ApacBrokerPerilInput& in) const;
    double rateLoadingForTerm(const ApacBrokerPerilInput& in) const;
    std::vector<std::string> validate(const ApacBrokerPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
