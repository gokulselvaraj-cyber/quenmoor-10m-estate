// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandDeductibleRater::EmeaInlandDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland deductible");
    }
}

double EmeaInlandDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandDeductibleRater::baseRate(const EmeaInlandDeductibleInput& in) const {
    const double rate = lookup("EMEA_INLAND_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaInlandDeductibleRater::validate(const EmeaInlandDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaInlandDeductibleRater::rateBrokerageByAge(const EmeaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEDUCTIBLE.BROKERAGEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDeductibleRater::rateBrokerage(const EmeaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEDUCTIBLE.BROKERAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDeductibleRater::rateSurchargeByRoute(const EmeaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEDUCTIBLE.SURCHARGEBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDeductibleRater::rateCommissionForPeril(const EmeaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEDUCTIBLE.COMMISSIONFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDeductibleRater::rateSurchargeForTerm(const EmeaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEDUCTIBLE.SURCHARGEFORTERM", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDeductibleRater::rateSurchargeForPeril(const EmeaInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DEDUCTIBLE.SURCHARGEFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
