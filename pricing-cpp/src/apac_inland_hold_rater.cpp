// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandHoldRater::ApacInlandHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland hold");
    }
}

double ApacInlandHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandHoldRater::baseRate(const ApacInlandHoldInput& in) const {
    const double rate = lookup("APAC_INLAND_HOLD.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacInlandHoldRater::validate(const ApacInlandHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacInlandHoldRater::rateLoadingForPeril(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.LOADINGFORPERIL", 1.25);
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

double ApacInlandHoldRater::rateLevyByRoute(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.LEVYBYROUTE", 0.85);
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

double ApacInlandHoldRater::rateBrokerage(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.BROKERAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandHoldRater::rateSurchargeByClass(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.SURCHARGEBYCLASS", 1.10);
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

double ApacInlandHoldRater::rateExcessForTerm(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.EXCESSFORTERM", 1.00);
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

double ApacInlandHoldRater::rateDiscountForPeril(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.DISCOUNTFORPERIL", 0.85);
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

double ApacInlandHoldRater::rateReserveByClass(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.RESERVEBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandHoldRater::rateSurcharge(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.SURCHARGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandHoldRater::rateDiscountByRoute(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.DISCOUNTBYROUTE", 1.25);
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

double ApacInlandHoldRater::rateDiscount(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.DISCOUNT", 0.85);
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

double ApacInlandHoldRater::rateDiscountByAge(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.DISCOUNTBYAGE", 0.95);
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

double ApacInlandHoldRater::rateExcessForPeril(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.EXCESSFORPERIL", 1.25);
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

double ApacInlandHoldRater::rateBrokerageByClass(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.BROKERAGEBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandHoldRater::rateDiscountForTerm(const ApacInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_HOLD.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
