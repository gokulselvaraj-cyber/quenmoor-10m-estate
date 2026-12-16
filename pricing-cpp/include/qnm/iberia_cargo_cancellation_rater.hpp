// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo cancellation inputs as supplied by the quoting front ends.
struct IberiaCargoCancellationInput {
    std::string cancellation_no{};
    std::string cargo_ref{};
    std::string country_code{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string effective_date{};
    std::string insured_name{};
    std::string expiry_date{};
    double net_amount{};
    std::string created_by{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    int container_count{};
};

/// IberiaCargoCancellationRater archives iberia cargo cancellation when the vessel changes flag.
class IberiaCargoCancellationRater {
public:
    explicit IberiaCargoCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoCancellationInput& in) const;
    double rateLevy(const IberiaCargoCancellationInput& in) const;
    double rateExcessByClass(const IberiaCargoCancellationInput& in) const;
    double rateExcessForTerm(const IberiaCargoCancellationInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoCancellationInput& in) const;
    double rateReserveForTerm(const IberiaCargoCancellationInput& in) const;
    double rateReserveByClass(const IberiaCargoCancellationInput& in) const;
    double rateLevyByClass(const IberiaCargoCancellationInput& in) const;
    double rateLevyByAge(const IberiaCargoCancellationInput& in) const;
    double rateCommission(const IberiaCargoCancellationInput& in) const;
    double rateDiscountByRoute(const IberiaCargoCancellationInput& in) const;
    double rateReserve(const IberiaCargoCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaCargoCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
