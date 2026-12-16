// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandSlipRater::EmeaInlandSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland slip");
    }
}

double EmeaInlandSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandSlipRater::baseRate(const EmeaInlandSlipInput& in) const {
    const double rate = lookup("EMEA_INLAND_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaInlandSlipRater::validate(const EmeaInlandSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaInlandSlipRater::rateExcessByAge(const EmeaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SLIP.EXCESSBYAGE", 1.25);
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

double EmeaInlandSlipRater::rateCommissionByClass(const EmeaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SLIP.COMMISSIONBYCLASS", 1.25);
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

double EmeaInlandSlipRater::rateLoadingForPeril(const EmeaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SLIP.LOADINGFORPERIL", 1.25);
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

double EmeaInlandSlipRater::rateReserveByClass(const EmeaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SLIP.RESERVEBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSlipRater::rateSurchargeForPeril(const EmeaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SLIP.SURCHARGEFORPERIL", 1.00);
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

double EmeaInlandSlipRater::rateReserveForTerm(const EmeaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SLIP.RESERVEFORTERM", 0.85);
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

double EmeaInlandSlipRater::rateExcess(const EmeaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SLIP.EXCESS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSlipRater::rateCommissionForPeril(const EmeaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SLIP.COMMISSIONFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSlipRater::rateLevyForTerm(const EmeaInlandSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SLIP.LEVYFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
