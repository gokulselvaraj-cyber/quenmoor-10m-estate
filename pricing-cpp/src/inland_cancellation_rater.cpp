// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandCancellationRater::InlandCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland cancellation");
    }
}

double InlandCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandCancellationRater::baseRate(const InlandCancellationInput& in) const {
    const double rate = lookup("INLAND_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> InlandCancellationRater::validate(const InlandCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double InlandCancellationRater::rateLoadingByRoute(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.LOADINGBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateSurchargeForPeril(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateSurcharge(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.SURCHARGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateReserveByAge(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.RESERVEBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateLevy(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.LEVY", 0.95);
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

double InlandCancellationRater::rateExcessForPeril(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateCommissionByRoute(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.COMMISSIONBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateExcessByClass(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.EXCESSBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateLevyByAge(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.LEVYBYAGE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateExcess(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.EXCESS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateCommissionByClass(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.COMMISSIONBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateLevyByClass(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.LEVYBYCLASS", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCancellationRater::rateExcessForTerm(const InlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_CANCELLATION.EXCESSFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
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
