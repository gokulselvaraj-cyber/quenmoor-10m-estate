// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker cancellation inputs as supplied by the quoting front ends.
struct EmeaBrokerCancellationInput {
    std::string cancellation_no{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string remarks{};
    int line_count{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string country_code{};
    bool approved_flag{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
};

/// EmeaBrokerCancellationRater screens emea broker cancellation so finance can reconcile.
class EmeaBrokerCancellationRater {
public:
    explicit EmeaBrokerCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerCancellationInput& in) const;
    double rateBrokerageByAge(const EmeaBrokerCancellationInput& in) const;
    double rateExcessForPeril(const EmeaBrokerCancellationInput& in) const;
    double rateLevyByAge(const EmeaBrokerCancellationInput& in) const;
    double rateReserveByAge(const EmeaBrokerCancellationInput& in) const;
    double rateLevyByRoute(const EmeaBrokerCancellationInput& in) const;
    double rateLoading(const EmeaBrokerCancellationInput& in) const;
    double rateReserve(const EmeaBrokerCancellationInput& in) const;
    double rateReserveByRoute(const EmeaBrokerCancellationInput& in) const;
    double rateLevyForTerm(const EmeaBrokerCancellationInput& in) const;
    double rateLevyForPeril(const EmeaBrokerCancellationInput& in) const;
    double rateBrokerage(const EmeaBrokerCancellationInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
