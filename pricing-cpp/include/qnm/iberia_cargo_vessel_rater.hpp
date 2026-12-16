// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo vessel inputs as supplied by the quoting front ends.
struct IberiaCargoVesselInput {
    std::string vessel_no{};
    std::string cargo_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string currency_code{};
    std::string port_of_discharge{};
    int quantity{};
    double rate_pct{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string treaty_ref{};
    double tax_amount{};
    int priority{};
};

/// IberiaCargoVesselRater reports on iberia cargo vessel for the quarter-end accrual.
class IberiaCargoVesselRater {
public:
    explicit IberiaCargoVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoVesselInput& in) const;
    double rateLoadingForTerm(const IberiaCargoVesselInput& in) const;
    double rateDiscount(const IberiaCargoVesselInput& in) const;
    double rateDiscountForPeril(const IberiaCargoVesselInput& in) const;
    double rateDiscountForTerm(const IberiaCargoVesselInput& in) const;
    double rateBrokerageByAge(const IberiaCargoVesselInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoVesselInput& in) const;
    std::vector<std::string> validate(const IberiaCargoVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
