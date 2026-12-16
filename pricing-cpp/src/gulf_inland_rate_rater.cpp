// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandRateRater::GulfInlandRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland rate");
    }
}

double GulfInlandRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandRateRater::baseRate(const GulfInlandRateInput& in) const {
    const double rate = lookup("GULF_INLAND_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfInlandRateRater::validate(const GulfInlandRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double GulfInlandRateRater::rateSurchargeByAge(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.SURCHARGEBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandRateRater::rateLevyByClass(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.LEVYBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandRateRater::rateReserveByClass(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.RESERVEBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandRateRater::rateBrokerageForPeril(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.BROKERAGEFORPERIL", 1.00);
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

double GulfInlandRateRater::rateDiscount(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.DISCOUNT", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandRateRater::rateReserveForTerm(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.RESERVEFORTERM", 0.95);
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

double GulfInlandRateRater::rateBrokerageByRoute(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.BROKERAGEBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandRateRater::rateExcessByAge(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.EXCESSBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandRateRater::rateBrokerage(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.BROKERAGE", 1.10);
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

double GulfInlandRateRater::rateLoadingByClass(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandRateRater::rateLoading(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.LOADING", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandRateRater::rateSurchargeForTerm(const GulfInlandRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RATE.SURCHARGEFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
