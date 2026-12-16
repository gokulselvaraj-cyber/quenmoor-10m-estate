// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitPerilRater::NordicTransitPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit peril");
    }
}

double NordicTransitPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitPerilRater::baseRate(const NordicTransitPerilInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicTransitPerilRater::validate(const NordicTransitPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicTransitPerilRater::rateReserveForTerm(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.RESERVEFORTERM", 1.10);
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

double NordicTransitPerilRater::rateCommissionByAge(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.COMMISSIONBYAGE", 1.10);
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

double NordicTransitPerilRater::rateExcessByClass(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.EXCESSBYCLASS", 1.25);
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

double NordicTransitPerilRater::rateSurchargeForPeril(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.SURCHARGEFORPERIL", 1.25);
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

double NordicTransitPerilRater::rateCommission(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.COMMISSION", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPerilRater::rateDiscount(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.DISCOUNT", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPerilRater::rateLevyForTerm(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.LEVYFORTERM", 1.10);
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

double NordicTransitPerilRater::rateExcessByRoute(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.EXCESSBYROUTE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPerilRater::rateLevy(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.LEVY", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPerilRater::rateExcessForTerm(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.EXCESSFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPerilRater::rateLoadingByClass(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.LOADINGBYCLASS", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitPerilRater::rateBrokerageForTerm(const NordicTransitPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_PERIL.BROKERAGEFORTERM", 1.00);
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

}  // namespace qnm::pricing
