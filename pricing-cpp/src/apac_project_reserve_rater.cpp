// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectReserveRater::ApacProjectReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project reserve");
    }
}

double ApacProjectReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectReserveRater::baseRate(const ApacProjectReserveInput& in) const {
    const double rate = lookup("APAC_PROJECT_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacProjectReserveRater::validate(const ApacProjectReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacProjectReserveRater::rateLoadingForTerm(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.LOADINGFORTERM", 1.00);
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

double ApacProjectReserveRater::rateCommissionByAge(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.COMMISSIONBYAGE", 1.10);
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

double ApacProjectReserveRater::rateDiscountForPeril(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.DISCOUNTFORPERIL", 1.25);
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

double ApacProjectReserveRater::rateCommissionByClass(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.COMMISSIONBYCLASS", 0.95);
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

double ApacProjectReserveRater::rateSurcharge(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.SURCHARGE", 1.10);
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

double ApacProjectReserveRater::rateSurchargeByRoute(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.SURCHARGEBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReserveRater::rateDiscount(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.DISCOUNT", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReserveRater::rateLevyByAge(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.LEVYBYAGE", 1.10);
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

double ApacProjectReserveRater::rateReserveForTerm(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.RESERVEFORTERM", 1.25);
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

double ApacProjectReserveRater::rateBrokerageByClass(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.BROKERAGEBYCLASS", 1.00);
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

double ApacProjectReserveRater::rateCommissionForTerm(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.COMMISSIONFORTERM", 0.85);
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

double ApacProjectReserveRater::rateLevyByRoute(const ApacProjectReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RESERVE.LEVYBYROUTE", 1.25);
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

}  // namespace qnm::pricing
