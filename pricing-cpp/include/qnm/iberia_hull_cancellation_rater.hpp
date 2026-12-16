// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull cancellation inputs as supplied by the quoting front ends.
struct IberiaHullCancellationInput {
    std::string cancellation_no{};
    std::string hull_ref{};
    std::string updated_ts{};
    int quantity{};
    double sum_insured{};
    int priority{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    double tax_amount{};
};

/// IberiaHullCancellationRater flags iberia hull cancellation when the vessel changes flag.
class IberiaHullCancellationRater {
public:
    explicit IberiaHullCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullCancellationInput& in) const;
    double rateLevyForTerm(const IberiaHullCancellationInput& in) const;
    double rateBrokerageForPeril(const IberiaHullCancellationInput& in) const;
    double rateDiscountByClass(const IberiaHullCancellationInput& in) const;
    double rateBrokerage(const IberiaHullCancellationInput& in) const;
    double rateLoadingByRoute(const IberiaHullCancellationInput& in) const;
    double rateDiscountForPeril(const IberiaHullCancellationInput& in) const;
    double rateExcessByRoute(const IberiaHullCancellationInput& in) const;
    double rateReserveByClass(const IberiaHullCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaHullCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
