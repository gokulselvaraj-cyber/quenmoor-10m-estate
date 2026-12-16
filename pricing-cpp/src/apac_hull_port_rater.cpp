// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullPortRater::ApacHullPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull port");
    }
}

double ApacHullPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullPortRater::baseRate(const ApacHullPortInput& in) const {
    const double rate = lookup("APAC_HULL_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacHullPortRater::validate(const ApacHullPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacHullPortRater::rateReserveByAge(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.RESERVEBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPortRater::rateDiscountByClass(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.DISCOUNTBYCLASS", 0.95);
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

double ApacHullPortRater::rateExcessByAge(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.EXCESSBYAGE", 0.95);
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

double ApacHullPortRater::rateSurchargeByClass(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.SURCHARGEBYCLASS", 0.85);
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

double ApacHullPortRater::rateLoadingByRoute(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.LOADINGBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPortRater::rateSurchargeByAge(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPortRater::rateDiscountByRoute(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.DISCOUNTBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPortRater::rateExcessByClass(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.EXCESSBYCLASS", 1.10);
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

double ApacHullPortRater::rateCommissionByAge(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.COMMISSIONBYAGE", 1.25);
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

double ApacHullPortRater::rateLoadingForPeril(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullPortRater::rateExcessForPeril(const ApacHullPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_PORT.EXCESSFORPERIL", 1.25);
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

}  // namespace qnm::pricing
