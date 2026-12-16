// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetTariffRater::EmeaFleetTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet tariff");
    }
}

double EmeaFleetTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetTariffRater::baseRate(const EmeaFleetTariffInput& in) const {
    const double rate = lookup("EMEA_FLEET_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaFleetTariffRater::validate(const EmeaFleetTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaFleetTariffRater::rateBrokerageByAge(const EmeaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_TARIFF.BROKERAGEBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetTariffRater::rateCommissionForPeril(const EmeaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_TARIFF.COMMISSIONFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetTariffRater::rateCommissionByAge(const EmeaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_TARIFF.COMMISSIONBYAGE", 0.85);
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

double EmeaFleetTariffRater::rateLoadingByClass(const EmeaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_TARIFF.LOADINGBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetTariffRater::rateLoading(const EmeaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_TARIFF.LOADING", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetTariffRater::rateLoadingForPeril(const EmeaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_TARIFF.LOADINGFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetTariffRater::rateLoadingByRoute(const EmeaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_TARIFF.LOADINGBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetTariffRater::rateDiscountForTerm(const EmeaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_TARIFF.DISCOUNTFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetTariffRater::rateExcessByClass(const EmeaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_TARIFF.EXCESSBYCLASS", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetTariffRater::rateLevyByAge(const EmeaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_TARIFF.LEVYBYAGE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
