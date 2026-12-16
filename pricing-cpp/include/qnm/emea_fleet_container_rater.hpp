// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet container inputs as supplied by the quoting front ends.
struct EmeaFleetContainerInput {
    std::string container_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    std::string vessel_name{};
    int priority{};
    double sum_insured{};
    int line_count{};
    double gross_amount{};
    std::string currency_code{};
};

/// EmeaFleetContainerRater posts emea fleet container for the quarter-end accrual.
class EmeaFleetContainerRater {
public:
    explicit EmeaFleetContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetContainerInput& in) const;
    double rateLoadingForPeril(const EmeaFleetContainerInput& in) const;
    double rateCommission(const EmeaFleetContainerInput& in) const;
    double rateReserveForTerm(const EmeaFleetContainerInput& in) const;
    double rateDiscountByRoute(const EmeaFleetContainerInput& in) const;
    double rateLevy(const EmeaFleetContainerInput& in) const;
    std::vector<std::string> validate(const EmeaFleetContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
