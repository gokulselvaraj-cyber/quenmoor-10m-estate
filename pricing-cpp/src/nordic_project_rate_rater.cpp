// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectRateRater::NordicProjectRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project rate");
    }
}

double NordicProjectRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectRateRater::baseRate(const NordicProjectRateInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicProjectRateRater::validate(const NordicProjectRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicProjectRateRater::rateExcessByAge(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.EXCESSBYAGE", 1.00);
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

double NordicProjectRateRater::rateCommissionByAge(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.COMMISSIONBYAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRateRater::rateLevy(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.LEVY", 0.95);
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

double NordicProjectRateRater::rateReserveByRoute(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.RESERVEBYROUTE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRateRater::rateBrokerageByAge(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.BROKERAGEBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRateRater::rateBrokerageByRoute(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.BROKERAGEBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRateRater::rateLevyByRoute(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.LEVYBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRateRater::rateCommissionByClass(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.COMMISSIONBYCLASS", 1.00);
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

double NordicProjectRateRater::rateLoadingByAge(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.LOADINGBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRateRater::rateCommission(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.COMMISSION", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectRateRater::rateDiscountForPeril(const NordicProjectRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_RATE.DISCOUNTFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
