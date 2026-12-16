// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectCommissionRater::NordicProjectCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project commission");
    }
}

double NordicProjectCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectCommissionRater::baseRate(const NordicProjectCommissionInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicProjectCommissionRater::validate(const NordicProjectCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicProjectCommissionRater::rateCommission(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.COMMISSION", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCommissionRater::rateLevyByRoute(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.LEVYBYROUTE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCommissionRater::rateExcessByRoute(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.EXCESSBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCommissionRater::rateDiscountByClass(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.DISCOUNTBYCLASS", 1.10);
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

double NordicProjectCommissionRater::rateDiscount(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.DISCOUNT", 0.85);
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

double NordicProjectCommissionRater::rateDiscountForPeril(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.DISCOUNTFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCommissionRater::rateBrokerageByClass(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.BROKERAGEBYCLASS", 0.85);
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

double NordicProjectCommissionRater::rateReserveForPeril(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.RESERVEFORPERIL", 1.25);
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

double NordicProjectCommissionRater::rateSurchargeByAge(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.SURCHARGEBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCommissionRater::rateLoading(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.LOADING", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCommissionRater::rateSurchargeForPeril(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.SURCHARGEFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCommissionRater::rateReserveByAge(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.RESERVEBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectCommissionRater::rateSurcharge(const NordicProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_COMMISSION.SURCHARGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
