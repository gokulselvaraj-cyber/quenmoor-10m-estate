// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageRouteRater::IberiaStorageRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage route");
    }
}

double IberiaStorageRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageRouteRater::baseRate(const IberiaStorageRouteInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_ROUTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaStorageRouteRater::validate(const IberiaStorageRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaStorageRouteRater::rateDiscount(const IberiaStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ROUTE.DISCOUNT", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRouteRater::rateSurchargeByAge(const IberiaStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ROUTE.SURCHARGEBYAGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRouteRater::rateExcessByRoute(const IberiaStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ROUTE.EXCESSBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRouteRater::rateBrokerageForTerm(const IberiaStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ROUTE.BROKERAGEFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRouteRater::rateBrokerageByAge(const IberiaStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ROUTE.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRouteRater::rateReserveByAge(const IberiaStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ROUTE.RESERVEBYAGE", 1.25);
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

double IberiaStorageRouteRater::rateDiscountForPeril(const IberiaStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ROUTE.DISCOUNTFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRouteRater::rateExcessByAge(const IberiaStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ROUTE.EXCESSBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageRouteRater::rateSurchargeForTerm(const IberiaStorageRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ROUTE.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
