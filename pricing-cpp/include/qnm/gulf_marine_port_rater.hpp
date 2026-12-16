// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine port inputs as supplied by the quoting front ends.
struct GulfMarinePortInput {
    std::string port_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string vessel_name{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double sum_insured{};
    double tax_amount{};
    std::string status_code{};
    bool lien_flag{};
    std::string remarks{};
    std::string voyage_ref{};
};

/// GulfMarinePortRater allocates gulf marine port for the quarter-end accrual.
class GulfMarinePortRater {
public:
    explicit GulfMarinePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarinePortInput& in) const;
    double rateDiscount(const GulfMarinePortInput& in) const;
    double rateLoadingForTerm(const GulfMarinePortInput& in) const;
    double rateCommissionForPeril(const GulfMarinePortInput& in) const;
    double rateExcessByRoute(const GulfMarinePortInput& in) const;
    double rateBrokerage(const GulfMarinePortInput& in) const;
    double rateBrokerageByRoute(const GulfMarinePortInput& in) const;
    double rateLoadingByAge(const GulfMarinePortInput& in) const;
    double rateDiscountForTerm(const GulfMarinePortInput& in) const;
    double rateLevyForTerm(const GulfMarinePortInput& in) const;
    double rateReserveForPeril(const GulfMarinePortInput& in) const;
    double rateLoading(const GulfMarinePortInput& in) const;
    std::vector<std::string> validate(const GulfMarinePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
