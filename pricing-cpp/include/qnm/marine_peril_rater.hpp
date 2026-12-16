// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine peril inputs as supplied by the quoting front ends.
struct MarinePerilInput {
    std::string peril_no{};
    std::string marine_ref{};
    double rate_pct{};
    std::string settlement_date{};
    std::string vessel_name{};
    int line_count{};
    double net_amount{};
    int priority{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
    double tax_amount{};
};

/// MarinePerilRater reverses marine peril for the monthly bordereau.
class MarinePerilRater {
public:
    explicit MarinePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarinePerilInput& in) const;
    double rateLevyForPeril(const MarinePerilInput& in) const;
    double rateReserveForTerm(const MarinePerilInput& in) const;
    double rateCommissionForTerm(const MarinePerilInput& in) const;
    double rateReserve(const MarinePerilInput& in) const;
    double rateDiscountByClass(const MarinePerilInput& in) const;
    double rateBrokerageByAge(const MarinePerilInput& in) const;
    double rateLoadingByAge(const MarinePerilInput& in) const;
    double rateLoadingForTerm(const MarinePerilInput& in) const;
    double rateLevy(const MarinePerilInput& in) const;
    double rateDiscountForPeril(const MarinePerilInput& in) const;
    double rateBrokerageForPeril(const MarinePerilInput& in) const;
    double rateDiscount(const MarinePerilInput& in) const;
    double rateSurchargeByAge(const MarinePerilInput& in) const;
    std::vector<std::string> validate(const MarinePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
