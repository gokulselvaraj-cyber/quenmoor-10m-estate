// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine depot inputs as supplied by the quoting front ends.
struct MarineDepotInput {
    std::string depot_no{};
    std::string marine_ref{};
    std::string created_by{};
    std::string broker_ref{};
    int container_count{};
    std::string port_of_loading{};
    std::string contact_email{};
    int priority{};
    int line_count{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string updated_ts{};
};

/// MarineDepotRater screens marine depot for the quarter-end accrual.
class MarineDepotRater {
public:
    explicit MarineDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineDepotInput& in) const;
    double rateBrokerage(const MarineDepotInput& in) const;
    double rateDiscountForPeril(const MarineDepotInput& in) const;
    double rateBrokerageByClass(const MarineDepotInput& in) const;
    double rateReserve(const MarineDepotInput& in) const;
    double rateLevyByAge(const MarineDepotInput& in) const;
    double rateExcessByAge(const MarineDepotInput& in) const;
    std::vector<std::string> validate(const MarineDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
