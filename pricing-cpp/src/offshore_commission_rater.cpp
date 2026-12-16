// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreCommissionRater::OffshoreCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore commission");
    }
}

double OffshoreCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreCommissionRater::baseRate(const OffshoreCommissionInput& in) const {
    const double rate = lookup("OFFSHORE_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> OffshoreCommissionRater::validate(const OffshoreCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double OffshoreCommissionRater::rateExcessForTerm(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.EXCESSFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCommissionRater::rateCommissionByClass(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCommissionRater::rateLoadingForTerm(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.LOADINGFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCommissionRater::rateDiscount(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.DISCOUNT", 1.00);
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

double OffshoreCommissionRater::rateBrokerageByAge(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.BROKERAGEBYAGE", 1.10);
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

double OffshoreCommissionRater::rateLoading(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.LOADING", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCommissionRater::rateReserveByRoute(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.RESERVEBYROUTE", 1.25);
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

double OffshoreCommissionRater::rateExcessForPeril(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.EXCESSFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCommissionRater::rateLevyByRoute(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.LEVYBYROUTE", 0.85);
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

double OffshoreCommissionRater::rateCommissionByRoute(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.COMMISSIONBYROUTE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCommissionRater::rateBrokerageForPeril(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.BROKERAGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreCommissionRater::rateDiscountByClass(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.DISCOUNTBYCLASS", 1.25);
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

double OffshoreCommissionRater::rateExcessByRoute(const OffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_COMMISSION.EXCESSBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
