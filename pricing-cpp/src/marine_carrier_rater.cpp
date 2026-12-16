// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineCarrierRater::MarineCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine carrier");
    }
}

double MarineCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineCarrierRater::baseRate(const MarineCarrierInput& in) const {
    const double rate = lookup("MARINE_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> MarineCarrierRater::validate(const MarineCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double MarineCarrierRater::rateLevyForTerm(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.LEVYFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCarrierRater::rateLevyByAge(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.LEVYBYAGE", 1.25);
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

double MarineCarrierRater::rateLoadingByClass(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.LOADINGBYCLASS", 0.95);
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

double MarineCarrierRater::rateLoadingForTerm(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.LOADINGFORTERM", 1.10);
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

double MarineCarrierRater::rateLevyByClass(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.LEVYBYCLASS", 1.10);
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

double MarineCarrierRater::rateCommissionByClass(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.COMMISSIONBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCarrierRater::rateLoadingForPeril(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.LOADINGFORPERIL", 0.85);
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

double MarineCarrierRater::rateCommissionByAge(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.COMMISSIONBYAGE", 1.10);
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

double MarineCarrierRater::rateBrokerage(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.BROKERAGE", 1.10);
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

double MarineCarrierRater::rateExcessByAge(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.EXCESSBYAGE", 1.00);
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

double MarineCarrierRater::rateReserveByAge(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.RESERVEBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCarrierRater::rateSurchargeForPeril(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.SURCHARGEFORPERIL", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCarrierRater::rateReserveByClass(const MarineCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CARRIER.RESERVEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
