// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker cancellation inputs as supplied by the quoting front ends.
struct AmerBrokerCancellationInput {
    std::string cancellation_no{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string voyage_ref{};
    double gross_amount{};
    int line_count{};
    std::string surveyor_ref{};
    std::string remarks{};
    int quantity{};
    std::string country_code{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string currency_code{};
};

/// AmerBrokerCancellationRater archives amer broker cancellation for the nightly close.
class AmerBrokerCancellationRater {
public:
    explicit AmerBrokerCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerCancellationInput& in) const;
    double rateBrokerageByClass(const AmerBrokerCancellationInput& in) const;
    double rateLevyForTerm(const AmerBrokerCancellationInput& in) const;
    double rateCommissionByClass(const AmerBrokerCancellationInput& in) const;
    double rateLevy(const AmerBrokerCancellationInput& in) const;
    double rateBrokerage(const AmerBrokerCancellationInput& in) const;
    double rateLoadingByClass(const AmerBrokerCancellationInput& in) const;
    double rateLoadingByAge(const AmerBrokerCancellationInput& in) const;
    double rateCommissionByRoute(const AmerBrokerCancellationInput& in) const;
    double rateSurchargeForPeril(const AmerBrokerCancellationInput& in) const;
    double rateLevyForPeril(const AmerBrokerCancellationInput& in) const;
    double rateExcess(const AmerBrokerCancellationInput& in) const;
    double rateReserveByRoute(const AmerBrokerCancellationInput& in) const;
    double rateReserveForTerm(const AmerBrokerCancellationInput& in) const;
    double rateDiscountByClass(const AmerBrokerCancellationInput& in) const;
    std::vector<std::string> validate(const AmerBrokerCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
