// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullLineslipRater::HullLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull lineslip");
    }
}

double HullLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullLineslipRater::baseRate(const HullLineslipInput& in) const {
    const double rate = lookup("HULL_LINESLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> HullLineslipRater::validate(const HullLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double HullLineslipRater::rateLoadingByAge(const HullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LINESLIP.LOADINGBYAGE", 1.00);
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

double HullLineslipRater::rateExcessByRoute(const HullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LINESLIP.EXCESSBYROUTE", 1.10);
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

double HullLineslipRater::rateCommissionByRoute(const HullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LINESLIP.COMMISSIONBYROUTE", 1.10);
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

double HullLineslipRater::rateLoadingByClass(const HullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LINESLIP.LOADINGBYCLASS", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullLineslipRater::rateBrokerageForTerm(const HullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LINESLIP.BROKERAGEFORTERM", 0.95);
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

double HullLineslipRater::rateCommissionForTerm(const HullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LINESLIP.COMMISSIONFORTERM", 0.95);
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

double HullLineslipRater::rateLevyByClass(const HullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LINESLIP.LEVYBYCLASS", 1.25);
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

double HullLineslipRater::rateReserveByAge(const HullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LINESLIP.RESERVEBYAGE", 1.10);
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

double HullLineslipRater::rateDiscountForTerm(const HullLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_LINESLIP.DISCOUNTFORTERM", 0.85);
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

}  // namespace qnm::pricing
