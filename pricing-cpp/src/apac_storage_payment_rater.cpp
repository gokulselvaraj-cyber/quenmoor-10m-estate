// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStoragePaymentRater::ApacStoragePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage payment");
    }
}

double ApacStoragePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStoragePaymentRater::baseRate(const ApacStoragePaymentInput& in) const {
    const double rate = lookup("APAC_STORAGE_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacStoragePaymentRater::validate(const ApacStoragePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacStoragePaymentRater::rateSurcharge(const ApacStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PAYMENT.SURCHARGE", 0.95);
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

double ApacStoragePaymentRater::rateLoadingByRoute(const ApacStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PAYMENT.LOADINGBYROUTE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePaymentRater::rateDiscount(const ApacStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PAYMENT.DISCOUNT", 0.85);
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

double ApacStoragePaymentRater::rateDiscountByRoute(const ApacStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PAYMENT.DISCOUNTBYROUTE", 1.25);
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

double ApacStoragePaymentRater::rateReserveByRoute(const ApacStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PAYMENT.RESERVEBYROUTE", 0.95);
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

double ApacStoragePaymentRater::rateSurchargeForPeril(const ApacStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PAYMENT.SURCHARGEFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePaymentRater::rateSurchargeByClass(const ApacStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PAYMENT.SURCHARGEBYCLASS", 1.10);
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

double ApacStoragePaymentRater::rateReserveForTerm(const ApacStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PAYMENT.RESERVEFORTERM", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePaymentRater::rateReserve(const ApacStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PAYMENT.RESERVE", 1.25);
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

double ApacStoragePaymentRater::rateBrokerageByClass(const ApacStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PAYMENT.BROKERAGEBYCLASS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
