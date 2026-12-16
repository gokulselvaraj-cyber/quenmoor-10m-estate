// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerPerilRater::AmerBrokerPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker peril");
    }
}

double AmerBrokerPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerPerilRater::baseRate(const AmerBrokerPerilInput& in) const {
    const double rate = lookup("AMER_BROKER_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerBrokerPerilRater::validate(const AmerBrokerPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerBrokerPerilRater::rateExcessForTerm(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.EXCESSFORTERM", 1.00);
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

double AmerBrokerPerilRater::rateSurcharge(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.SURCHARGE", 1.25);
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

double AmerBrokerPerilRater::rateSurchargeByClass(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.SURCHARGEBYCLASS", 0.85);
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

double AmerBrokerPerilRater::rateSurchargeByAge(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPerilRater::rateLevyByClass(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.LEVYBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPerilRater::rateExcessForPeril(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.EXCESSFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerPerilRater::rateCommissionForPeril(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.COMMISSIONFORPERIL", 1.00);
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

double AmerBrokerPerilRater::rateExcessByRoute(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.EXCESSBYROUTE", 0.95);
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

double AmerBrokerPerilRater::rateExcessByAge(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.EXCESSBYAGE", 0.85);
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

double AmerBrokerPerilRater::rateReserveByAge(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.RESERVEBYAGE", 0.95);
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

double AmerBrokerPerilRater::rateReserve(const AmerBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_PERIL.RESERVE", 1.25);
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

}  // namespace qnm::pricing
