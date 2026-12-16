// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerCancellationRater::AmerBrokerCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker cancellation");
    }
}

double AmerBrokerCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerCancellationRater::baseRate(const AmerBrokerCancellationInput& in) const {
    const double rate = lookup("AMER_BROKER_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerBrokerCancellationRater::validate(const AmerBrokerCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerBrokerCancellationRater::rateBrokerageByClass(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.BROKERAGEBYCLASS", 1.25);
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

double AmerBrokerCancellationRater::rateLevyForTerm(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.LEVYFORTERM", 0.85);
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

double AmerBrokerCancellationRater::rateCommissionByClass(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.COMMISSIONBYCLASS", 1.00);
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

double AmerBrokerCancellationRater::rateLevy(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.LEVY", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCancellationRater::rateBrokerage(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.BROKERAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCancellationRater::rateLoadingByClass(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.LOADINGBYCLASS", 0.85);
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

double AmerBrokerCancellationRater::rateLoadingByAge(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.LOADINGBYAGE", 0.95);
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

double AmerBrokerCancellationRater::rateCommissionByRoute(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.COMMISSIONBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCancellationRater::rateSurchargeForPeril(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.SURCHARGEFORPERIL", 1.00);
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

double AmerBrokerCancellationRater::rateLevyForPeril(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.LEVYFORPERIL", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCancellationRater::rateExcess(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.EXCESS", 0.85);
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

double AmerBrokerCancellationRater::rateReserveByRoute(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.RESERVEBYROUTE", 0.95);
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

double AmerBrokerCancellationRater::rateReserveForTerm(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.RESERVEFORTERM", 1.25);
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

double AmerBrokerCancellationRater::rateDiscountByClass(const AmerBrokerCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CANCELLATION.DISCOUNTBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
