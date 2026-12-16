// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetInsuredRater::IberiaFleetInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet insured");
    }
}

double IberiaFleetInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetInsuredRater::baseRate(const IberiaFleetInsuredInput& in) const {
    const double rate = lookup("IBERIA_FLEET_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaFleetInsuredRater::validate(const IberiaFleetInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaFleetInsuredRater::rateBrokerageByAge(const IberiaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSURED.BROKERAGEBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInsuredRater::rateCommission(const IberiaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSURED.COMMISSION", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInsuredRater::rateCommissionForTerm(const IberiaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSURED.COMMISSIONFORTERM", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInsuredRater::rateLoadingForTerm(const IberiaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSURED.LOADINGFORTERM", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInsuredRater::rateDiscountForTerm(const IberiaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSURED.DISCOUNTFORTERM", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetInsuredRater::rateCommissionForPeril(const IberiaFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_INSURED.COMMISSIONFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
