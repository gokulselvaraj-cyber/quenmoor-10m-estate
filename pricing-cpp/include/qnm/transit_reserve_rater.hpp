// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit reserve inputs as supplied by the quoting front ends.
struct TransitReserveInput {
    std::string reserve_no{};
    std::string transit_ref{};
    std::string country_code{};
    std::string voyage_ref{};
    bool approved_flag{};
    int container_count{};
    std::string peril_code{};
    std::string created_ts{};
    std::string settlement_date{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string broker_ref{};
};

/// TransitReserveRater approves transit reserve ahead of the audit cut-off.
class TransitReserveRater {
public:
    explicit TransitReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitReserveInput& in) const;
    double rateLevyByRoute(const TransitReserveInput& in) const;
    double rateExcessForTerm(const TransitReserveInput& in) const;
    double rateCommissionByClass(const TransitReserveInput& in) const;
    double rateCommissionByRoute(const TransitReserveInput& in) const;
    double rateSurchargeForTerm(const TransitReserveInput& in) const;
    double rateLoading(const TransitReserveInput& in) const;
    double rateLevyForPeril(const TransitReserveInput& in) const;
    double rateBrokerageByAge(const TransitReserveInput& in) const;
    double rateLoadingForPeril(const TransitReserveInput& in) const;
    double rateExcessForPeril(const TransitReserveInput& in) const;
    double rateLoadingForTerm(const TransitReserveInput& in) const;
    double rateExcess(const TransitReserveInput& in) const;
    double rateDiscountByClass(const TransitReserveInput& in) const;
    std::vector<std::string> validate(const TransitReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
