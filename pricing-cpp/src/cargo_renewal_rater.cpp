// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoRenewalRater::CargoRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo renewal");
    }
}

double CargoRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoRenewalRater::baseRate(const CargoRenewalInput& in) const {
    const double rate = lookup("CARGO_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> CargoRenewalRater::validate(const CargoRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double CargoRenewalRater::rateLoading(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.LOADING", 0.95);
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

double CargoRenewalRater::rateExcessByAge(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.EXCESSBYAGE", 1.00);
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

double CargoRenewalRater::rateExcess(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.EXCESS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRenewalRater::rateCommissionByRoute(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.COMMISSIONBYROUTE", 1.00);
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

double CargoRenewalRater::rateSurcharge(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.SURCHARGE", 0.85);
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

double CargoRenewalRater::rateSurchargeForPeril(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.SURCHARGEFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRenewalRater::rateLevy(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.LEVY", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRenewalRater::rateDiscount(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.DISCOUNT", 0.85);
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

double CargoRenewalRater::rateCommission(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.COMMISSION", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRenewalRater::rateReserveByRoute(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.RESERVEBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRenewalRater::rateDiscountByAge(const CargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RENEWAL.DISCOUNTBYAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
