// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectLineslipRater::ApacProjectLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project lineslip");
    }
}

double ApacProjectLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectLineslipRater::baseRate(const ApacProjectLineslipInput& in) const {
    const double rate = lookup("APAC_PROJECT_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacProjectLineslipRater::validate(const ApacProjectLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacProjectLineslipRater::rateBrokerage(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.BROKERAGE", 0.85);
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

double ApacProjectLineslipRater::rateCommissionByClass(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.COMMISSIONBYCLASS", 1.25);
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

double ApacProjectLineslipRater::rateSurchargeByRoute(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.SURCHARGEBYROUTE", 1.10);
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

double ApacProjectLineslipRater::rateReserveByAge(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.RESERVEBYAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLineslipRater::rateSurchargeForPeril(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.SURCHARGEFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLineslipRater::rateExcessForTerm(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.EXCESSFORTERM", 1.00);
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

double ApacProjectLineslipRater::rateLoading(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.LOADING", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLineslipRater::rateLoadingByClass(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.LOADINGBYCLASS", 1.10);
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

double ApacProjectLineslipRater::rateDiscountForPeril(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.DISCOUNTFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLineslipRater::rateDiscountByAge(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.DISCOUNTBYAGE", 0.95);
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

double ApacProjectLineslipRater::rateLoadingByRoute(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.LOADINGBYROUTE", 1.10);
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

double ApacProjectLineslipRater::rateExcessForPeril(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.EXCESSFORPERIL", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectLineslipRater::rateDiscountByClass(const ApacProjectLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_LINESLIP.DISCOUNTBYCLASS", 1.10);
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

}  // namespace qnm::pricing
