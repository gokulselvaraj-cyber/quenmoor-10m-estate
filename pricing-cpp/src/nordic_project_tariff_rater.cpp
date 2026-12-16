// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectTariffRater::NordicProjectTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project tariff");
    }
}

double NordicProjectTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectTariffRater::baseRate(const NordicProjectTariffInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicProjectTariffRater::validate(const NordicProjectTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicProjectTariffRater::rateReserveByClass(const NordicProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TARIFF.RESERVEBYCLASS", 0.85);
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

double NordicProjectTariffRater::rateLoadingByRoute(const NordicProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TARIFF.LOADINGBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectTariffRater::rateExcess(const NordicProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TARIFF.EXCESS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectTariffRater::rateDiscountByRoute(const NordicProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TARIFF.DISCOUNTBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectTariffRater::rateDiscountForPeril(const NordicProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TARIFF.DISCOUNTFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectTariffRater::rateLevyForTerm(const NordicProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_TARIFF.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
