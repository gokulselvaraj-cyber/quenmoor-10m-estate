// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoCancellationRater::EmeaCargoCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo cancellation");
    }
}

double EmeaCargoCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoCancellationRater::baseRate(const EmeaCargoCancellationInput& in) const {
    const double rate = lookup("EMEA_CARGO_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaCargoCancellationRater::validate(const EmeaCargoCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaCargoCancellationRater::rateBrokerageByClass(const EmeaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CANCELLATION.BROKERAGEBYCLASS", 1.00);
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

double EmeaCargoCancellationRater::rateLoadingForPeril(const EmeaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CANCELLATION.LOADINGFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCancellationRater::rateReserveForPeril(const EmeaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CANCELLATION.RESERVEFORPERIL", 0.85);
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

double EmeaCargoCancellationRater::rateExcessForTerm(const EmeaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CANCELLATION.EXCESSFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCancellationRater::rateSurchargeByRoute(const EmeaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CANCELLATION.SURCHARGEBYROUTE", 0.95);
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

double EmeaCargoCancellationRater::rateLoadingByRoute(const EmeaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CANCELLATION.LOADINGBYROUTE", 1.00);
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

double EmeaCargoCancellationRater::rateLoadingForTerm(const EmeaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CANCELLATION.LOADINGFORTERM", 0.85);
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

double EmeaCargoCancellationRater::rateBrokerageByRoute(const EmeaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CANCELLATION.BROKERAGEBYROUTE", 1.10);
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

double EmeaCargoCancellationRater::rateExcessByAge(const EmeaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CANCELLATION.EXCESSBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoCancellationRater::rateCommissionByClass(const EmeaCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CANCELLATION.COMMISSIONBYCLASS", 1.00);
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

}  // namespace qnm::pricing
