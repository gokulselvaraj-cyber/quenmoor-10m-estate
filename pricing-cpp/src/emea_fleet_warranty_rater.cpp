// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetWarrantyRater::EmeaFleetWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet warranty");
    }
}

double EmeaFleetWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetWarrantyRater::baseRate(const EmeaFleetWarrantyInput& in) const {
    const double rate = lookup("EMEA_FLEET_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaFleetWarrantyRater::validate(const EmeaFleetWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaFleetWarrantyRater::rateLevyByAge(const EmeaFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_WARRANTY.LEVYBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetWarrantyRater::rateDiscount(const EmeaFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_WARRANTY.DISCOUNT", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetWarrantyRater::rateDiscountByAge(const EmeaFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_WARRANTY.DISCOUNTBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetWarrantyRater::rateLoadingByClass(const EmeaFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_WARRANTY.LOADINGBYCLASS", 0.85);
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

double EmeaFleetWarrantyRater::rateCommissionByAge(const EmeaFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_WARRANTY.COMMISSIONBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetWarrantyRater::rateBrokerageByClass(const EmeaFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_WARRANTY.BROKERAGEBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetWarrantyRater::rateDiscountForTerm(const EmeaFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_WARRANTY.DISCOUNTFORTERM", 1.25);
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

double EmeaFleetWarrantyRater::rateBrokerageByRoute(const EmeaFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_WARRANTY.BROKERAGEBYROUTE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetWarrantyRater::rateReserveByAge(const EmeaFleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_WARRANTY.RESERVEBYAGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
