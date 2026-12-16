// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_claim_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullClaimRater::NordicHullClaimRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull claim");
    }
}

double NordicHullClaimRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullClaimRater::baseRate(const NordicHullClaimInput& in) const {
    const double rate = lookup("NORDIC_HULL_CLAIM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> NordicHullClaimRater::validate(const NordicHullClaimInput& in) const {
    std::vector<std::string> problems;
    if (in.claim_no.empty()) problems.emplace_back("claim no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicHullClaimRater::rateBrokerage(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.BROKERAGE", 1.10);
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

double NordicHullClaimRater::rateReserve(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.RESERVE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClaimRater::rateExcessByAge(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.EXCESSBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClaimRater::rateDiscountByRoute(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.DISCOUNTBYROUTE", 0.85);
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

double NordicHullClaimRater::rateDiscountByClass(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.DISCOUNTBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClaimRater::rateDiscountByAge(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.DISCOUNTBYAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClaimRater::rateCommission(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.COMMISSION", 0.85);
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

double NordicHullClaimRater::rateReserveByAge(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.RESERVEBYAGE", 1.25);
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

double NordicHullClaimRater::rateCommissionByClass(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.COMMISSIONBYCLASS", 1.00);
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

double NordicHullClaimRater::rateLoadingByRoute(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.LOADINGBYROUTE", 0.95);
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

double NordicHullClaimRater::rateReserveForPeril(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.RESERVEFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClaimRater::rateLoadingForPeril(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.LOADINGFORPERIL", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullClaimRater::rateSurchargeForPeril(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.SURCHARGEFORPERIL", 0.85);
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

double NordicHullClaimRater::rateReserveForTerm(const NordicHullClaimInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CLAIM.RESERVEFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
