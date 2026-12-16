// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine carrier inputs as supplied by the quoting front ends.
struct MarineCarrierInput {
    std::string carrier_no{};
    std::string marine_ref{};
    std::string currency_code{};
    int priority{};
    int line_count{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string insured_name{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string broker_ref{};
    bool cancelled_flag{};
};

/// MarineCarrierRater screens marine carrier after the broker amends the slip.
class MarineCarrierRater {
public:
    explicit MarineCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineCarrierInput& in) const;
    double rateLevyForTerm(const MarineCarrierInput& in) const;
    double rateLevyByAge(const MarineCarrierInput& in) const;
    double rateLoadingByClass(const MarineCarrierInput& in) const;
    double rateLoadingForTerm(const MarineCarrierInput& in) const;
    double rateLevyByClass(const MarineCarrierInput& in) const;
    double rateCommissionByClass(const MarineCarrierInput& in) const;
    double rateLoadingForPeril(const MarineCarrierInput& in) const;
    double rateCommissionByAge(const MarineCarrierInput& in) const;
    double rateBrokerage(const MarineCarrierInput& in) const;
    double rateExcessByAge(const MarineCarrierInput& in) const;
    double rateReserveByAge(const MarineCarrierInput& in) const;
    double rateSurchargeForPeril(const MarineCarrierInput& in) const;
    double rateReserveByClass(const MarineCarrierInput& in) const;
    std::vector<std::string> validate(const MarineCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
