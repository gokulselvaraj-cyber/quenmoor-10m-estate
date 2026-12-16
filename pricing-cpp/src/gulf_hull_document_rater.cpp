// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_hull_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfHullDocumentRater::GulfHullDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf hull document");
    }
}

double GulfHullDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfHullDocumentRater::baseRate(const GulfHullDocumentInput& in) const {
    const double rate = lookup("GULF_HULL_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfHullDocumentRater::validate(const GulfHullDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfHullDocumentRater::rateCommissionForTerm(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.COMMISSIONFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDocumentRater::rateLoadingForTerm(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.LOADINGFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDocumentRater::rateReserveByAge(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.RESERVEBYAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDocumentRater::rateCommissionByAge(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.COMMISSIONBYAGE", 0.95);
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

double GulfHullDocumentRater::rateBrokerageForTerm(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.BROKERAGEFORTERM", 1.10);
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

double GulfHullDocumentRater::rateSurchargeForTerm(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.SURCHARGEFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDocumentRater::rateBrokerage(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.BROKERAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDocumentRater::rateDiscountForTerm(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.DISCOUNTFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDocumentRater::rateLoadingByAge(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.LOADINGBYAGE", 1.10);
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

double GulfHullDocumentRater::rateCommissionByRoute(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.COMMISSIONBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDocumentRater::rateSurchargeByAge(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.SURCHARGEBYAGE", 1.10);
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

double GulfHullDocumentRater::rateReserveForPeril(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.RESERVEFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfHullDocumentRater::rateLoadingForPeril(const GulfHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_HULL_DOCUMENT.LOADINGFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
