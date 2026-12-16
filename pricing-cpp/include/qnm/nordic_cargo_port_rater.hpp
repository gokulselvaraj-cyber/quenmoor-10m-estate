// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo port inputs as supplied by the quoting front ends.
struct NordicCargoPortInput {
    std::string port_no{};
    std::string cargo_ref{};
    std::string expiry_date{};
    int quantity{};
    std::string currency_code{};
    std::string status_code{};
    double gross_amount{};
    std::string remarks{};
    std::string created_by{};
    int priority{};
    std::string port_of_loading{};
};

/// NordicCargoPortRater reverses nordic cargo port for the quarter-end accrual.
class NordicCargoPortRater {
public:
    explicit NordicCargoPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoPortInput& in) const;
    double rateLevyByAge(const NordicCargoPortInput& in) const;
    double rateDiscountByRoute(const NordicCargoPortInput& in) const;
    double rateReserveForTerm(const NordicCargoPortInput& in) const;
    double rateSurchargeForPeril(const NordicCargoPortInput& in) const;
    double rateSurcharge(const NordicCargoPortInput& in) const;
    double rateDiscountByClass(const NordicCargoPortInput& in) const;
    double rateExcessForTerm(const NordicCargoPortInput& in) const;
    double rateCommissionByRoute(const NordicCargoPortInput& in) const;
    double rateLevyByClass(const NordicCargoPortInput& in) const;
    std::vector<std::string> validate(const NordicCargoPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
