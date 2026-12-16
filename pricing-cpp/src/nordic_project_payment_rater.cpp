// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectPaymentRater::NordicProjectPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project payment");
    }
}

double NordicProjectPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectPaymentRater::baseRate(const NordicProjectPaymentInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicProjectPaymentRater::validate(const NordicProjectPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicProjectPaymentRater::rateLevyForTerm(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.LEVYFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPaymentRater::rateLoadingByAge(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.LOADINGBYAGE", 0.95);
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

double NordicProjectPaymentRater::rateCommissionByClass(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.COMMISSIONBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPaymentRater::rateBrokerageForTerm(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.BROKERAGEFORTERM", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPaymentRater::rateCommission(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.COMMISSION", 1.25);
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

double NordicProjectPaymentRater::rateExcessByAge(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.EXCESSBYAGE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPaymentRater::rateReserveForPeril(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.RESERVEFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPaymentRater::rateSurchargeByClass(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.SURCHARGEBYCLASS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPaymentRater::rateSurchargeByAge(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.SURCHARGEBYAGE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPaymentRater::rateExcessForPeril(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.EXCESSFORPERIL", 1.25);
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

double NordicProjectPaymentRater::rateLoadingByRoute(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectPaymentRater::rateDiscountByAge(const NordicProjectPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_PAYMENT.DISCOUNTBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
