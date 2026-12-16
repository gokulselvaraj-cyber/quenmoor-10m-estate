// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker cancellation inputs as supplied by the quoting front ends.
struct ApacBrokerCancellationInput {
    std::string cancellation_no{};
    std::string broker_ref{};
    double deductible_amount{};
    double rate_pct{};
    std::string remarks{};
    int line_count{};
    double reserve_amount{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string insured_name{};
};

/// ApacBrokerCancellationRater reverses apac broker cancellation when the vessel changes flag.
class ApacBrokerCancellationRater {
public:
    explicit ApacBrokerCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerCancellationInput& in) const;
    double rateLevyByAge(const ApacBrokerCancellationInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerCancellationInput& in) const;
    double rateReserveByClass(const ApacBrokerCancellationInput& in) const;
    double rateExcessByAge(const ApacBrokerCancellationInput& in) const;
    double rateDiscountByRoute(const ApacBrokerCancellationInput& in) const;
    double rateExcessForPeril(const ApacBrokerCancellationInput& in) const;
    double rateSurchargeByClass(const ApacBrokerCancellationInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerCancellationInput& in) const;
    double rateLevyByRoute(const ApacBrokerCancellationInput& in) const;
    double rateLoadingByAge(const ApacBrokerCancellationInput& in) const;
    std::vector<std::string> validate(const ApacBrokerCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
