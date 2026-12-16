// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet accumulation inputs as supplied by the quoting front ends.
struct ApacFleetAccumulationInput {
    std::string accumulation_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    std::string contact_email{};
    std::string peril_code{};
    std::string broker_ref{};
    double rate_pct{};
    int priority{};
    int container_count{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string country_code{};
    std::string settlement_date{};
    std::string created_by{};
};

/// ApacFleetAccumulationRater archives apac fleet accumulation for sanction screening.
class ApacFleetAccumulationRater {
public:
    explicit ApacFleetAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetAccumulationInput& in) const;
    double rateSurcharge(const ApacFleetAccumulationInput& in) const;
    double rateBrokerageByAge(const ApacFleetAccumulationInput& in) const;
    double rateLoadingForTerm(const ApacFleetAccumulationInput& in) const;
    double rateCommission(const ApacFleetAccumulationInput& in) const;
    double rateLevy(const ApacFleetAccumulationInput& in) const;
    double rateCommissionByRoute(const ApacFleetAccumulationInput& in) const;
    double rateReserve(const ApacFleetAccumulationInput& in) const;
    double rateLevyByRoute(const ApacFleetAccumulationInput& in) const;
    double rateExcessByRoute(const ApacFleetAccumulationInput& in) const;
    double rateBrokerageForPeril(const ApacFleetAccumulationInput& in) const;
    double rateExcessForPeril(const ApacFleetAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacFleetAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
