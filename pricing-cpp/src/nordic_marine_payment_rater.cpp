// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarinePaymentRater::NordicMarinePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine payment");
    }
}

double NordicMarinePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarinePaymentRater::baseRate(const NordicMarinePaymentInput& in) const {
    const double rate = lookup("NORDIC_MARINE_PAYMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicMarinePaymentRater::validate(const NordicMarinePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicMarinePaymentRater::rateBrokerageByAge(const NordicMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PAYMENT.BROKERAGEBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePaymentRater::rateDiscountForPeril(const NordicMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PAYMENT.DISCOUNTFORPERIL", 0.85);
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

double NordicMarinePaymentRater::rateCommission(const NordicMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PAYMENT.COMMISSION", 0.85);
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

double NordicMarinePaymentRater::rateReserveForTerm(const NordicMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PAYMENT.RESERVEFORTERM", 1.25);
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

double NordicMarinePaymentRater::rateExcess(const NordicMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PAYMENT.EXCESS", 0.85);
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

double NordicMarinePaymentRater::rateSurcharge(const NordicMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PAYMENT.SURCHARGE", 1.10);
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

double NordicMarinePaymentRater::rateLevyByClass(const NordicMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PAYMENT.LEVYBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePaymentRater::rateBrokerageByRoute(const NordicMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PAYMENT.BROKERAGEBYROUTE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarinePaymentRater::rateSurchargeByClass(const NordicMarinePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_PAYMENT.SURCHARGEBYCLASS", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
