// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet treaty inputs as supplied by the quoting front ends.
struct GulfFleetTreatyInput {
    std::string treaty_no{};
    std::string fleet_ref{};
    std::string remarks{};
    double deductible_amount{};
    int quantity{};
    double sum_insured{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string peril_code{};
    std::string broker_ref{};
    double tax_amount{};
    double net_amount{};
};

/// GulfFleetTreatyRater reverses gulf fleet treaty so finance can reconcile.
class GulfFleetTreatyRater {
public:
    explicit GulfFleetTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetTreatyInput& in) const;
    double rateBrokerageForPeril(const GulfFleetTreatyInput& in) const;
    double rateLevyForTerm(const GulfFleetTreatyInput& in) const;
    double rateExcessByAge(const GulfFleetTreatyInput& in) const;
    double rateBrokerageByAge(const GulfFleetTreatyInput& in) const;
    double rateBrokerage(const GulfFleetTreatyInput& in) const;
    double rateDiscountByAge(const GulfFleetTreatyInput& in) const;
    double rateSurchargeForPeril(const GulfFleetTreatyInput& in) const;
    double rateReserveByClass(const GulfFleetTreatyInput& in) const;
    double rateCommissionByClass(const GulfFleetTreatyInput& in) const;
    double rateBrokerageByRoute(const GulfFleetTreatyInput& in) const;
    double rateReserveByAge(const GulfFleetTreatyInput& in) const;
    double rateCommissionForPeril(const GulfFleetTreatyInput& in) const;
    double rateReserveForPeril(const GulfFleetTreatyInput& in) const;
    std::vector<std::string> validate(const GulfFleetTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
