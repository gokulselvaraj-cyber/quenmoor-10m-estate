// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitTariffRater::IberiaTransitTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit tariff");
    }
}

double IberiaTransitTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitTariffRater::baseRate(const IberiaTransitTariffInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_TARIFF.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaTransitTariffRater::validate(const IberiaTransitTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaTransitTariffRater::rateReserveForPeril(const IberiaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TARIFF.RESERVEFORPERIL", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitTariffRater::rateSurchargeForTerm(const IberiaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TARIFF.SURCHARGEFORTERM", 0.85);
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

double IberiaTransitTariffRater::rateReserveForTerm(const IberiaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TARIFF.RESERVEFORTERM", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitTariffRater::rateCommissionByRoute(const IberiaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TARIFF.COMMISSIONBYROUTE", 0.95);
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

double IberiaTransitTariffRater::rateLoadingByAge(const IberiaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TARIFF.LOADINGBYAGE", 1.00);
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

double IberiaTransitTariffRater::rateLevyByClass(const IberiaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TARIFF.LEVYBYCLASS", 1.10);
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

double IberiaTransitTariffRater::rateBrokerageByClass(const IberiaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TARIFF.BROKERAGEBYCLASS", 1.00);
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

double IberiaTransitTariffRater::rateDiscountForTerm(const IberiaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TARIFF.DISCOUNTFORTERM", 1.00);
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

double IberiaTransitTariffRater::rateLoadingForPeril(const IberiaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TARIFF.LOADINGFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitTariffRater::rateLoadingByRoute(const IberiaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_TARIFF.LOADINGBYROUTE", 0.85);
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

}  // namespace qnm::pricing
