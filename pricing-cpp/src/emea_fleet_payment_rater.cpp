// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetPaymentRater::EmeaFleetPaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet payment");
    }
}

double EmeaFleetPaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetPaymentRater::baseRate(const EmeaFleetPaymentInput& in) const {
    const double rate = lookup("EMEA_FLEET_PAYMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaFleetPaymentRater::validate(const EmeaFleetPaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaFleetPaymentRater::rateReserveByRoute(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.RESERVEBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPaymentRater::rateDiscountByClass(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPaymentRater::rateSurchargeByClass(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.SURCHARGEBYCLASS", 1.10);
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

double EmeaFleetPaymentRater::rateExcessByRoute(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.EXCESSBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPaymentRater::rateBrokerageForTerm(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.BROKERAGEFORTERM", 1.00);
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

double EmeaFleetPaymentRater::rateSurchargeByAge(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.SURCHARGEBYAGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPaymentRater::rateExcessForPeril(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPaymentRater::rateReserveForPeril(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.RESERVEFORPERIL", 0.85);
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

double EmeaFleetPaymentRater::rateExcessByClass(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.EXCESSBYCLASS", 1.00);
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

double EmeaFleetPaymentRater::rateSurchargeForPeril(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.SURCHARGEFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPaymentRater::rateBrokerageByAge(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.BROKERAGEBYAGE", 1.10);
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

double EmeaFleetPaymentRater::rateCommissionForTerm(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.COMMISSIONFORTERM", 0.85);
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

double EmeaFleetPaymentRater::rateReserve(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.RESERVE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetPaymentRater::rateLoadingForTerm(const EmeaFleetPaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_PAYMENT.LOADINGFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
