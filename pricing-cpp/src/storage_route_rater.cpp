// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageRouteRater::StorageRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage route");
    }
}

double StorageRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageRouteRater::baseRate(const StorageRouteInput& in) const {
    const double rate = lookup("STORAGE_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> StorageRouteRater::validate(const StorageRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double StorageRouteRater::rateBrokerageForPeril(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.BROKERAGEFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRouteRater::rateCommission(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.COMMISSION", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRouteRater::rateCommissionForPeril(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.COMMISSIONFORPERIL", 1.00);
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

double StorageRouteRater::rateCommissionForTerm(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.COMMISSIONFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRouteRater::rateExcessByRoute(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.EXCESSBYROUTE", 1.00);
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

double StorageRouteRater::rateDiscount(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.DISCOUNT", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRouteRater::rateDiscountByRoute(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.DISCOUNTBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRouteRater::rateReserve(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.RESERVE", 1.00);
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

double StorageRouteRater::rateSurcharge(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.SURCHARGE", 0.95);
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

double StorageRouteRater::rateSurchargeByRoute(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.SURCHARGEBYROUTE", 1.25);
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

double StorageRouteRater::rateBrokerageForTerm(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.BROKERAGEFORTERM", 0.85);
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

double StorageRouteRater::rateCommissionByClass(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.COMMISSIONBYCLASS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRouteRater::rateDiscountForPeril(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.DISCOUNTFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageRouteRater::rateBrokerageByAge(const StorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_ROUTE.BROKERAGEBYAGE", 0.95);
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
