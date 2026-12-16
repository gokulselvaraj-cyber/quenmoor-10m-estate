// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine container inputs as supplied by the quoting front ends.
struct GulfMarineContainerInput {
    std::string container_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string peril_code{};
    bool cancelled_flag{};
    int quantity{};
    std::string currency_code{};
    double rate_pct{};
    std::string settlement_date{};
    double gross_amount{};
    int priority{};
    std::string insured_name{};
};

/// GulfMarineContainerRater approves gulf marine container for the quarter-end accrual.
class GulfMarineContainerRater {
public:
    explicit GulfMarineContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineContainerInput& in) const;
    double rateCommissionForTerm(const GulfMarineContainerInput& in) const;
    double rateReserveForPeril(const GulfMarineContainerInput& in) const;
    double rateSurcharge(const GulfMarineContainerInput& in) const;
    double rateDiscount(const GulfMarineContainerInput& in) const;
    double rateLevyByRoute(const GulfMarineContainerInput& in) const;
    std::vector<std::string> validate(const GulfMarineContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
