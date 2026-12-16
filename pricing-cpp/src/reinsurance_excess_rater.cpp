// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceExcessRater::ReinsuranceExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance excess");
    }
}

double ReinsuranceExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceExcessRater::baseRate(const ReinsuranceExcessInput& in) const {
    const double rate = lookup("REINSURANCE_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ReinsuranceExcessRater::validate(const ReinsuranceExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ReinsuranceExcessRater::rateDiscount(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.DISCOUNT", 1.25);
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

double ReinsuranceExcessRater::rateReserveByRoute(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.RESERVEBYROUTE", 1.00);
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

double ReinsuranceExcessRater::rateBrokerage(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.BROKERAGE", 1.25);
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

double ReinsuranceExcessRater::rateLoadingByClass(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.LOADINGBYCLASS", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceExcessRater::rateLevyByClass(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.LEVYBYCLASS", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceExcessRater::rateReserveByClass(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.RESERVEBYCLASS", 1.25);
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

double ReinsuranceExcessRater::rateDiscountByClass(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.DISCOUNTBYCLASS", 0.85);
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

double ReinsuranceExcessRater::rateDiscountByAge(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.DISCOUNTBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceExcessRater::rateLevyByAge(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.LEVYBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceExcessRater::rateReserveForTerm(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.RESERVEFORTERM", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceExcessRater::rateLevy(const ReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXCESS.LEVY", 0.95);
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

}  // namespace qnm::pricing
