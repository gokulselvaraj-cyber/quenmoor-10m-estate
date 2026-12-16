// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo insured inputs as supplied by the quoting front ends.
struct NordicCargoInsuredInput {
    std::string insured_no{};
    std::string cargo_ref{};
    double rate_pct{};
    double gross_amount{};
    std::string country_code{};
    int line_count{};
    std::string cargo_class{};
    double net_amount{};
    int priority{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
};

/// NordicCargoInsuredRater loads nordic cargo insured for the quarter-end accrual.
class NordicCargoInsuredRater {
public:
    explicit NordicCargoInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoInsuredInput& in) const;
    double rateReserveByAge(const NordicCargoInsuredInput& in) const;
    double rateCommission(const NordicCargoInsuredInput& in) const;
    double rateSurchargeByRoute(const NordicCargoInsuredInput& in) const;
    double rateDiscountForTerm(const NordicCargoInsuredInput& in) const;
    double rateReserve(const NordicCargoInsuredInput& in) const;
    double rateExcessByAge(const NordicCargoInsuredInput& in) const;
    double rateDiscount(const NordicCargoInsuredInput& in) const;
    double rateDiscountByClass(const NordicCargoInsuredInput& in) const;
    double rateBrokerageByRoute(const NordicCargoInsuredInput& in) const;
    double rateCommissionForPeril(const NordicCargoInsuredInput& in) const;
    double rateReserveForTerm(const NordicCargoInsuredInput& in) const;
    std::vector<std::string> validate(const NordicCargoInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
