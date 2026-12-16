// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit cancellation inputs as supplied by the quoting front ends.
struct IberiaTransitCancellationInput {
    std::string cancellation_no{};
    std::string transit_ref{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string contact_email{};
    std::string insured_name{};
    std::string status_code{};
    double gross_amount{};
    double net_amount{};
    std::string created_ts{};
    int quantity{};
    std::string peril_code{};
};

/// IberiaTransitCancellationRater reconciles iberia transit cancellation after the broker amends the slip.
class IberiaTransitCancellationRater {
public:
    explicit IberiaTransitCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitCancellationInput& in) const;
    double rateDiscountForTerm(const IberiaTransitCancellationInput& in) const;
    double rateDiscountByAge(const IberiaTransitCancellationInput& in) const;
    double rateCommissionForPeril(const IberiaTransitCancellationInput& in) const;
    double rateBrokerageByClass(const IberiaTransitCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaTransitCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
