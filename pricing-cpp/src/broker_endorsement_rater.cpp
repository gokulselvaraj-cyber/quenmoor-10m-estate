// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerEndorsementRater::BrokerEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker endorsement");
    }
}

double BrokerEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerEndorsementRater::baseRate(const BrokerEndorsementInput& in) const {
    const double rate = lookup("BROKER_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> BrokerEndorsementRater::validate(const BrokerEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double BrokerEndorsementRater::rateBrokerage(const BrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ENDORSEMENT.BROKERAGE", 0.95);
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

double BrokerEndorsementRater::rateExcessByRoute(const BrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ENDORSEMENT.EXCESSBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerEndorsementRater::rateDiscountByRoute(const BrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ENDORSEMENT.DISCOUNTBYROUTE", 0.85);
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

double BrokerEndorsementRater::rateDiscountForPeril(const BrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ENDORSEMENT.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerEndorsementRater::rateExcessByClass(const BrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ENDORSEMENT.EXCESSBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerEndorsementRater::rateBrokerageByClass(const BrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ENDORSEMENT.BROKERAGEBYCLASS", 0.95);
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

double BrokerEndorsementRater::rateExcess(const BrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ENDORSEMENT.EXCESS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerEndorsementRater::rateDiscount(const BrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ENDORSEMENT.DISCOUNT", 1.10);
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

double BrokerEndorsementRater::rateCommissionForTerm(const BrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ENDORSEMENT.COMMISSIONFORTERM", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerEndorsementRater::rateLevyByAge(const BrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_ENDORSEMENT.LEVYBYAGE", 1.10);
    if (in.quantity > 1000000) {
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
