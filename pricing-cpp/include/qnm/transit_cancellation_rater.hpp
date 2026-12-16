// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit cancellation inputs as supplied by the quoting front ends.
struct TransitCancellationInput {
    std::string cancellation_no{};
    std::string transit_ref{};
    std::string insured_name{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string remarks{};
    int container_count{};
    std::string currency_code{};
    double gross_weight_kg{};
    double rate_pct{};
};

/// TransitCancellationRater reconciles transit cancellation so finance can reconcile.
class TransitCancellationRater {
public:
    explicit TransitCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitCancellationInput& in) const;
    double rateSurcharge(const TransitCancellationInput& in) const;
    double rateLevy(const TransitCancellationInput& in) const;
    double rateLevyByAge(const TransitCancellationInput& in) const;
    double rateReserveForPeril(const TransitCancellationInput& in) const;
    double rateSurchargeByAge(const TransitCancellationInput& in) const;
    double rateBrokerageByClass(const TransitCancellationInput& in) const;
    double rateExcessByRoute(const TransitCancellationInput& in) const;
    double rateExcessByClass(const TransitCancellationInput& in) const;
    double rateReserveByClass(const TransitCancellationInput& in) const;
    double rateExcessForPeril(const TransitCancellationInput& in) const;
    double rateLevyByClass(const TransitCancellationInput& in) const;
    std::vector<std::string> validate(const TransitCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
