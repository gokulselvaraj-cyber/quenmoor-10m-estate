// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandHoldRater::EmeaInlandHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland hold");
    }
}

double EmeaInlandHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandHoldRater::baseRate(const EmeaInlandHoldInput& in) const {
    const double rate = lookup("EMEA_INLAND_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaInlandHoldRater::validate(const EmeaInlandHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaInlandHoldRater::rateDiscountForTerm(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.DISCOUNTFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandHoldRater::rateSurchargeByClass(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.SURCHARGEBYCLASS", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandHoldRater::rateSurcharge(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.SURCHARGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandHoldRater::rateDiscountByAge(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.DISCOUNTBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandHoldRater::rateLevyByRoute(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.LEVYBYROUTE", 0.85);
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

double EmeaInlandHoldRater::rateReserve(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.RESERVE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandHoldRater::rateLevyByClass(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.LEVYBYCLASS", 0.85);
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

double EmeaInlandHoldRater::rateReserveByAge(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.RESERVEBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandHoldRater::rateExcessByClass(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.EXCESSBYCLASS", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandHoldRater::rateDiscountByRoute(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.DISCOUNTBYROUTE", 1.25);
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

double EmeaInlandHoldRater::rateReserveForPeril(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.RESERVEFORPERIL", 0.85);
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

double EmeaInlandHoldRater::rateLevy(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.LEVY", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandHoldRater::rateBrokerageByClass(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.BROKERAGEBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandHoldRater::rateDiscount(const EmeaInlandHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_HOLD.DISCOUNT", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
