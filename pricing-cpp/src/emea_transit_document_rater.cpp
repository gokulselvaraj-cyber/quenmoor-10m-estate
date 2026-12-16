// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitDocumentRater::EmeaTransitDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit document");
    }
}

double EmeaTransitDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitDocumentRater::baseRate(const EmeaTransitDocumentInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaTransitDocumentRater::validate(const EmeaTransitDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaTransitDocumentRater::rateBrokerageByClass(const EmeaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DOCUMENT.BROKERAGEBYCLASS", 0.95);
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

double EmeaTransitDocumentRater::rateLoadingByAge(const EmeaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DOCUMENT.LOADINGBYAGE", 1.25);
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

double EmeaTransitDocumentRater::rateExcess(const EmeaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DOCUMENT.EXCESS", 1.00);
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

double EmeaTransitDocumentRater::rateExcessByAge(const EmeaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DOCUMENT.EXCESSBYAGE", 0.95);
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

double EmeaTransitDocumentRater::rateDiscountByClass(const EmeaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DOCUMENT.DISCOUNTBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDocumentRater::rateLoadingByRoute(const EmeaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DOCUMENT.LOADINGBYROUTE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDocumentRater::rateSurchargeByAge(const EmeaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DOCUMENT.SURCHARGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
