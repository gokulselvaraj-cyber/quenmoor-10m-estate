// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_payment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshorePaymentRater::ApacOffshorePaymentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore payment");
    }
}

double ApacOffshorePaymentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshorePaymentRater::baseRate(const ApacOffshorePaymentInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_PAYMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacOffshorePaymentRater::validate(const ApacOffshorePaymentInput& in) const {
    std::vector<std::string> problems;
    if (in.payment_no.empty()) problems.emplace_back("payment no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacOffshorePaymentRater::rateSurchargeByAge(const ApacOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PAYMENT.SURCHARGEBYAGE", 0.85);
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

double ApacOffshorePaymentRater::rateSurcharge(const ApacOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PAYMENT.SURCHARGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshorePaymentRater::rateReserveForPeril(const ApacOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PAYMENT.RESERVEFORPERIL", 0.95);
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

double ApacOffshorePaymentRater::rateDiscountForTerm(const ApacOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PAYMENT.DISCOUNTFORTERM", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshorePaymentRater::rateBrokerageByRoute(const ApacOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PAYMENT.BROKERAGEBYROUTE", 0.95);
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

double ApacOffshorePaymentRater::rateExcessByRoute(const ApacOffshorePaymentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_PAYMENT.EXCESSBYROUTE", 1.10);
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

}  // namespace qnm::pricing
