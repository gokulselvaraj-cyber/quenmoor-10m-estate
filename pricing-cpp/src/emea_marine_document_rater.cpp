// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineDocumentRater::EmeaMarineDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine document");
    }
}

double EmeaMarineDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineDocumentRater::baseRate(const EmeaMarineDocumentInput& in) const {
    const double rate = lookup("EMEA_MARINE_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaMarineDocumentRater::validate(const EmeaMarineDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaMarineDocumentRater::rateCommissionByClass(const EmeaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DOCUMENT.COMMISSIONBYCLASS", 0.85);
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

double EmeaMarineDocumentRater::rateExcessForPeril(const EmeaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DOCUMENT.EXCESSFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineDocumentRater::rateDiscountByRoute(const EmeaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DOCUMENT.DISCOUNTBYROUTE", 0.95);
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

double EmeaMarineDocumentRater::rateReserveByClass(const EmeaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DOCUMENT.RESERVEBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineDocumentRater::rateDiscountByClass(const EmeaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DOCUMENT.DISCOUNTBYCLASS", 1.10);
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

double EmeaMarineDocumentRater::rateLoading(const EmeaMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_DOCUMENT.LOADING", 1.00);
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
