// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerExclusionRater::BrokerExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker exclusion");
    }
}

double BrokerExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerExclusionRater::baseRate(const BrokerExclusionInput& in) const {
    const double rate = lookup("BROKER_EXCLUSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> BrokerExclusionRater::validate(const BrokerExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double BrokerExclusionRater::rateLevyByAge(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.LEVYBYAGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExclusionRater::rateExcessForPeril(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExclusionRater::rateSurchargeByClass(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExclusionRater::rateLevyByClass(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.LEVYBYCLASS", 1.00);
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

double BrokerExclusionRater::rateLoadingForPeril(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.LOADINGFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExclusionRater::rateExcessForTerm(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.EXCESSFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExclusionRater::rateReserveByRoute(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.RESERVEBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExclusionRater::rateExcessByAge(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.EXCESSBYAGE", 0.85);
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

double BrokerExclusionRater::rateDiscountForTerm(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.DISCOUNTFORTERM", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExclusionRater::rateCommissionForPeril(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.COMMISSIONFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExclusionRater::rateReserveForTerm(const BrokerExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCLUSION.RESERVEFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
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
