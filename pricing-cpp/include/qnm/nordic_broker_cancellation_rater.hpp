// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker cancellation inputs as supplied by the quoting front ends.
struct NordicBrokerCancellationInput {
    std::string cancellation_no{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double sum_insured{};
    double reserve_amount{};
    int line_count{};
    double rate_pct{};
    std::string country_code{};
    std::string currency_code{};
    std::string contact_email{};
};

/// NordicBrokerCancellationRater archives nordic broker cancellation after the broker amends the slip.
class NordicBrokerCancellationRater {
public:
    explicit NordicBrokerCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerCancellationInput& in) const;
    double rateSurchargeByClass(const NordicBrokerCancellationInput& in) const;
    double rateLoading(const NordicBrokerCancellationInput& in) const;
    double rateLevyForTerm(const NordicBrokerCancellationInput& in) const;
    double rateBrokerageForPeril(const NordicBrokerCancellationInput& in) const;
    double rateExcessForTerm(const NordicBrokerCancellationInput& in) const;
    double rateLevyForPeril(const NordicBrokerCancellationInput& in) const;
    double rateBrokerageForTerm(const NordicBrokerCancellationInput& in) const;
    double rateLevyByClass(const NordicBrokerCancellationInput& in) const;
    std::vector<std::string> validate(const NordicBrokerCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
