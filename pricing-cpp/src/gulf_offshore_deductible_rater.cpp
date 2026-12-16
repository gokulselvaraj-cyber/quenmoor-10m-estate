// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreDeductibleRater::GulfOffshoreDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore deductible");
    }
}

double GulfOffshoreDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreDeductibleRater::baseRate(const GulfOffshoreDeductibleInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfOffshoreDeductibleRater::validate(const GulfOffshoreDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double GulfOffshoreDeductibleRater::rateExcessByRoute(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.EXCESSBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreDeductibleRater::rateSurchargeByAge(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.SURCHARGEBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreDeductibleRater::rateReserve(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.RESERVE", 1.10);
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

double GulfOffshoreDeductibleRater::rateReserveByClass(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.RESERVEBYCLASS", 0.85);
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

double GulfOffshoreDeductibleRater::rateCommissionByClass(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.COMMISSIONBYCLASS", 1.25);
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

double GulfOffshoreDeductibleRater::rateLoadingByAge(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.LOADINGBYAGE", 1.00);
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

double GulfOffshoreDeductibleRater::rateDiscountByAge(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.DISCOUNTBYAGE", 0.95);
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

double GulfOffshoreDeductibleRater::rateBrokerageByClass(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.BROKERAGEBYCLASS", 1.25);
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

double GulfOffshoreDeductibleRater::rateCommissionForTerm(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.COMMISSIONFORTERM", 0.95);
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

double GulfOffshoreDeductibleRater::rateDiscountForTerm(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.DISCOUNTFORTERM", 1.25);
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

double GulfOffshoreDeductibleRater::rateDiscountByRoute(const GulfOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_DEDUCTIBLE.DISCOUNTBYROUTE", 1.25);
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
