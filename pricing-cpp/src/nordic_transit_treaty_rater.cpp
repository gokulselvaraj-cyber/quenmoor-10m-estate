// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitTreatyRater::NordicTransitTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit treaty");
    }
}

double NordicTransitTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitTreatyRater::baseRate(const NordicTransitTreatyInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicTransitTreatyRater::validate(const NordicTransitTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicTransitTreatyRater::rateSurchargeForTerm(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.SURCHARGEFORTERM", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTreatyRater::rateLevyByRoute(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.LEVYBYROUTE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTreatyRater::rateExcessByAge(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.EXCESSBYAGE", 0.95);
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

double NordicTransitTreatyRater::rateLoadingByRoute(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.LOADINGBYROUTE", 1.25);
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

double NordicTransitTreatyRater::rateReserveByRoute(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTreatyRater::rateDiscountForTerm(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.DISCOUNTFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTreatyRater::rateLevyForPeril(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.LEVYFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTreatyRater::rateLoadingForTerm(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.LOADINGFORTERM", 1.00);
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

double NordicTransitTreatyRater::rateExcessForTerm(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.EXCESSFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitTreatyRater::rateSurchargeByAge(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.SURCHARGEBYAGE", 0.95);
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

double NordicTransitTreatyRater::rateDiscountByRoute(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.DISCOUNTBYROUTE", 0.95);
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

double NordicTransitTreatyRater::rateCommissionByClass(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.COMMISSIONBYCLASS", 0.85);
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

double NordicTransitTreatyRater::rateBrokerageByRoute(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.BROKERAGEBYROUTE", 1.25);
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

double NordicTransitTreatyRater::rateDiscount(const NordicTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_TREATY.DISCOUNT", 0.95);
    if (in.rate_pct > 25000000) {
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
