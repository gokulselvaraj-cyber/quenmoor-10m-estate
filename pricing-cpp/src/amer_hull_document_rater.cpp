// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullDocumentRater::AmerHullDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull document");
    }
}

double AmerHullDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullDocumentRater::baseRate(const AmerHullDocumentInput& in) const {
    const double rate = lookup("AMER_HULL_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerHullDocumentRater::validate(const AmerHullDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerHullDocumentRater::rateSurchargeForTerm(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.SURCHARGEFORTERM", 1.10);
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

double AmerHullDocumentRater::rateDiscountByAge(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.DISCOUNTBYAGE", 1.10);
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

double AmerHullDocumentRater::rateDiscountForTerm(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.DISCOUNTFORTERM", 0.85);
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

double AmerHullDocumentRater::rateBrokerage(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.BROKERAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullDocumentRater::rateLevyForTerm(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.LEVYFORTERM", 1.10);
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

double AmerHullDocumentRater::rateLoadingForPeril(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.LOADINGFORPERIL", 1.00);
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

double AmerHullDocumentRater::rateReserveByRoute(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.RESERVEBYROUTE", 1.10);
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

double AmerHullDocumentRater::rateBrokerageByRoute(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.BROKERAGEBYROUTE", 1.10);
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

double AmerHullDocumentRater::rateLoadingByRoute(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.LOADINGBYROUTE", 0.85);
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

double AmerHullDocumentRater::rateExcessByRoute(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.EXCESSBYROUTE", 1.10);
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

double AmerHullDocumentRater::rateBrokerageForPeril(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.BROKERAGEFORPERIL", 1.00);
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

double AmerHullDocumentRater::rateDiscount(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.DISCOUNT", 1.10);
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

double AmerHullDocumentRater::rateSurchargeForPeril(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.SURCHARGEFORPERIL", 1.25);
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

double AmerHullDocumentRater::rateDiscountForPeril(const AmerHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_DOCUMENT.DISCOUNTFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
