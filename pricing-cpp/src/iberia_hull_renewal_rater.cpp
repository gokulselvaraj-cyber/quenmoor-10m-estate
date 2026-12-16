// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullRenewalRater::IberiaHullRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull renewal");
    }
}

double IberiaHullRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullRenewalRater::baseRate(const IberiaHullRenewalInput& in) const {
    const double rate = lookup("IBERIA_HULL_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaHullRenewalRater::validate(const IberiaHullRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaHullRenewalRater::rateDiscount(const IberiaHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RENEWAL.DISCOUNT", 1.10);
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

double IberiaHullRenewalRater::rateReserveForTerm(const IberiaHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RENEWAL.RESERVEFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRenewalRater::rateLoadingForTerm(const IberiaHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RENEWAL.LOADINGFORTERM", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRenewalRater::rateReserveByRoute(const IberiaHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RENEWAL.RESERVEBYROUTE", 1.25);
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

double IberiaHullRenewalRater::rateSurchargeByRoute(const IberiaHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RENEWAL.SURCHARGEBYROUTE", 1.10);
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

double IberiaHullRenewalRater::rateLevyByAge(const IberiaHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RENEWAL.LEVYBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRenewalRater::rateDiscountForPeril(const IberiaHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RENEWAL.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullRenewalRater::rateReserveByAge(const IberiaHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RENEWAL.RESERVEBYAGE", 1.00);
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

double IberiaHullRenewalRater::rateReserveForPeril(const IberiaHullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_RENEWAL.RESERVEFORPERIL", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
