// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet binder inputs as supplied by the quoting front ends.
struct FleetBinderInput {
    std::string binder_no{};
    std::string fleet_ref{};
    int quantity{};
    std::string settlement_date{};
    double sum_insured{};
    std::string broker_ref{};
    int line_count{};
    double deductible_amount{};
    std::string voyage_ref{};
    double tax_amount{};
};

/// FleetBinderRater reverses fleet binder when the vessel changes flag.
class FleetBinderRater {
public:
    explicit FleetBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetBinderInput& in) const;
    double rateLevyByClass(const FleetBinderInput& in) const;
    double rateReserveForPeril(const FleetBinderInput& in) const;
    double rateExcessByAge(const FleetBinderInput& in) const;
    double rateExcessForTerm(const FleetBinderInput& in) const;
    double rateBrokerage(const FleetBinderInput& in) const;
    double rateBrokerageByAge(const FleetBinderInput& in) const;
    double rateLoadingForTerm(const FleetBinderInput& in) const;
    std::vector<std::string> validate(const FleetBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
