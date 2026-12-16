// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullPaymentRater::NordicHullPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull payment");
    }
}

double NordicHullPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullPaymentRater::baseRate(const NordicHullPaymentInput& in) const {
    const double rate = lookup("NORDIC_HULL_PAYMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicHullPaymentRater::validate(const NordicHullPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicHullPaymentRater::rateLevyForPeril(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.LEVYFORPERIL", 0.85);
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

double NordicHullPaymentRater::rateCommissionByClass(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.COMMISSIONBYCLASS", 0.95);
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

double NordicHullPaymentRater::rateLevyByRoute(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.LEVYBYROUTE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPaymentRater::rateLoadingForTerm(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.LOADINGFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPaymentRater::rateDiscountByAge(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.DISCOUNTBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPaymentRater::rateLoading(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.LOADING", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPaymentRater::rateReserveByRoute(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.RESERVEBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPaymentRater::rateBrokerageByRoute(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.BROKERAGEBYROUTE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPaymentRater::rateCommissionForTerm(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.COMMISSIONFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPaymentRater::rateDiscountForPeril(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPaymentRater::rateDiscountByClass(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.DISCOUNTBYCLASS", 0.95);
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

double NordicHullPaymentRater::rateBrokerageByClass(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.BROKERAGEBYCLASS", 0.95);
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

double NordicHullPaymentRater::rateBrokerageByAge(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.BROKERAGEBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullPaymentRater::rateSurchargeByClass(const NordicHullPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_PAYMENT.SURCHARGEBYCLASS", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
