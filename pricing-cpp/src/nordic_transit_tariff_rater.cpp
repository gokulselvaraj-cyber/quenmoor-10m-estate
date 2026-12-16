// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitTariffRater::NordicTransitTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit tariff");
    }
}

double NordicTransitTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitTariffRater::baseRate(const NordicTransitTariffInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicTransitTariffRater::validate(const NordicTransitTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicTransitTariffRater::rateDiscountByClass(const NordicTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TARIFF.DISCOUNTBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTariffRater::rateSurchargeByRoute(const NordicTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TARIFF.SURCHARGEBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTariffRater::rateLoadingForTerm(const NordicTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TARIFF.LOADINGFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTariffRater::rateDiscountForTerm(const NordicTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TARIFF.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTariffRater::rateExcess(const NordicTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TARIFF.EXCESS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTariffRater::rateCommission(const NordicTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TARIFF.COMMISSION", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
