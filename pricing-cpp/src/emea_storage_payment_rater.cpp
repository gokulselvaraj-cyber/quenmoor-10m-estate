// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStoragePaymentRater::EmeaStoragePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage payment");
    }
}

double EmeaStoragePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStoragePaymentRater::baseRate(const EmeaStoragePaymentInput& in) const {
    const double rate = lookup("EMEA_STORAGE_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaStoragePaymentRater::validate(const EmeaStoragePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaStoragePaymentRater::rateLoadingForTerm(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.LOADINGFORTERM", 1.25);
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

double EmeaStoragePaymentRater::rateLoadingByAge(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.LOADINGBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePaymentRater::rateBrokerageForTerm(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.BROKERAGEFORTERM", 1.25);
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

double EmeaStoragePaymentRater::rateDiscountByClass(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.DISCOUNTBYCLASS", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePaymentRater::rateLoadingByRoute(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePaymentRater::rateLoading(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.LOADING", 1.25);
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

double EmeaStoragePaymentRater::rateLevy(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.LEVY", 1.25);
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

double EmeaStoragePaymentRater::rateCommissionByRoute(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.COMMISSIONBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePaymentRater::rateReserveForPeril(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.RESERVEFORPERIL", 0.95);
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

double EmeaStoragePaymentRater::rateCommission(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.COMMISSION", 0.85);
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

double EmeaStoragePaymentRater::rateBrokerage(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.BROKERAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePaymentRater::rateDiscountByAge(const EmeaStoragePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PAYMENT.DISCOUNTBYAGE", 0.85);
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

}  // namespace qnm::pricing
