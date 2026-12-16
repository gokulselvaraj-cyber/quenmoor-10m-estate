// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceCancellationRater::ReinsuranceCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance cancellation");
    }
}

double ReinsuranceCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceCancellationRater::baseRate(const ReinsuranceCancellationInput& in) const {
    const double rate = lookup("REINSURANCE_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ReinsuranceCancellationRater::validate(const ReinsuranceCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ReinsuranceCancellationRater::rateCommissionByRoute(const ReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CANCELLATION.COMMISSIONBYROUTE", 0.95);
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

double ReinsuranceCancellationRater::rateExcessForPeril(const ReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CANCELLATION.EXCESSFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCancellationRater::rateBrokerage(const ReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CANCELLATION.BROKERAGE", 0.85);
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

double ReinsuranceCancellationRater::rateExcessByRoute(const ReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CANCELLATION.EXCESSBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCancellationRater::rateReserveForPeril(const ReinsuranceCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CANCELLATION.RESERVEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
