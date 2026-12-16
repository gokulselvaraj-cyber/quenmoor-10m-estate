// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet accumulation inputs as supplied by the quoting front ends.
struct EmeaFleetAccumulationInput {
    std::string accumulation_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    int quantity{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string treaty_ref{};
    double rate_pct{};
    int line_count{};
    double tax_amount{};
    std::string currency_code{};
    double reserve_amount{};
    std::string created_ts{};
};

/// EmeaFleetAccumulationRater extracts emea fleet accumulation for the nightly close.
class EmeaFleetAccumulationRater {
public:
    explicit EmeaFleetAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetAccumulationInput& in) const;
    double rateBrokerage(const EmeaFleetAccumulationInput& in) const;
    double rateSurchargeByRoute(const EmeaFleetAccumulationInput& in) const;
    double rateExcessByClass(const EmeaFleetAccumulationInput& in) const;
    double rateReserveByRoute(const EmeaFleetAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaFleetAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
