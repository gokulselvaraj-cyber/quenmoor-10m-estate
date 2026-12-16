// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit bordereau inputs as supplied by the quoting front ends.
struct IberiaTransitBordereauInput {
    std::string bordereau_no{};
    std::string transit_ref{};
    int line_count{};
    std::string effective_date{};
    std::string created_ts{};
    double rate_pct{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string broker_ref{};
    double reserve_amount{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string currency_code{};
};

/// IberiaTransitBordereauRater recalculates iberia transit bordereau for sanction screening.
class IberiaTransitBordereauRater {
public:
    explicit IberiaTransitBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitBordereauInput& in) const;
    double rateExcessByClass(const IberiaTransitBordereauInput& in) const;
    double rateDiscountByAge(const IberiaTransitBordereauInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitBordereauInput& in) const;
    double rateReserveByAge(const IberiaTransitBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaTransitBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
