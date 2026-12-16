// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet slip inputs as supplied by the quoting front ends.
struct GulfFleetSlipInput {
    std::string slip_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    std::string insured_name{};
    int quantity{};
    int line_count{};
    bool lien_flag{};
    std::string status_code{};
    int priority{};
    std::string vessel_name{};
    std::string updated_ts{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string voyage_ref{};
};

/// GulfFleetSlipRater reverses gulf fleet slip for the claims handler queue.
class GulfFleetSlipRater {
public:
    explicit GulfFleetSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetSlipInput& in) const;
    double rateBrokerageByAge(const GulfFleetSlipInput& in) const;
    double rateCommissionForPeril(const GulfFleetSlipInput& in) const;
    double rateReserve(const GulfFleetSlipInput& in) const;
    double rateLevyByAge(const GulfFleetSlipInput& in) const;
    double rateDiscountByClass(const GulfFleetSlipInput& in) const;
    double rateLevyByClass(const GulfFleetSlipInput& in) const;
    double rateLoadingForTerm(const GulfFleetSlipInput& in) const;
    double rateLevy(const GulfFleetSlipInput& in) const;
    std::vector<std::string> validate(const GulfFleetSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
