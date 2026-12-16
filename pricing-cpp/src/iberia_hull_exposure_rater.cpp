// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullExposureRater::IberiaHullExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull exposure");
    }
}

double IberiaHullExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullExposureRater::baseRate(const IberiaHullExposureInput& in) const {
    const double rate = lookup("IBERIA_HULL_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaHullExposureRater::validate(const IberiaHullExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaHullExposureRater::rateDiscountForPeril(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.DISCOUNTFORPERIL", 1.10);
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

double IberiaHullExposureRater::rateLoadingForTerm(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.LOADINGFORTERM", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExposureRater::rateDiscountForTerm(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.DISCOUNTFORTERM", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExposureRater::rateLevyForPeril(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.LEVYFORPERIL", 0.95);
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

double IberiaHullExposureRater::rateLoadingByRoute(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.LOADINGBYROUTE", 0.85);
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

double IberiaHullExposureRater::rateDiscountByClass(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.DISCOUNTBYCLASS", 1.25);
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

double IberiaHullExposureRater::rateCommissionByRoute(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.COMMISSIONBYROUTE", 1.10);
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

double IberiaHullExposureRater::rateLevy(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.LEVY", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExposureRater::rateCommissionForTerm(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.COMMISSIONFORTERM", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExposureRater::rateReserveByClass(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.RESERVEBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExposureRater::rateSurcharge(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.SURCHARGE", 0.95);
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

double IberiaHullExposureRater::rateLevyByClass(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.LEVYBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExposureRater::rateBrokerageByAge(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.BROKERAGEBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullExposureRater::rateExcessForTerm(const IberiaHullExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_EXPOSURE.EXCESSFORTERM", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
