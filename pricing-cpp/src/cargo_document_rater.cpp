// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoDocumentRater::CargoDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo document");
    }
}

double CargoDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoDocumentRater::baseRate(const CargoDocumentInput& in) const {
    const double rate = lookup("CARGO_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> CargoDocumentRater::validate(const CargoDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double CargoDocumentRater::rateSurchargeByAge(const CargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DOCUMENT.SURCHARGEBYAGE", 1.10);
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

double CargoDocumentRater::rateExcessByAge(const CargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DOCUMENT.EXCESSBYAGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDocumentRater::rateReserveByRoute(const CargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DOCUMENT.RESERVEBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDocumentRater::rateLevyByClass(const CargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DOCUMENT.LEVYBYCLASS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDocumentRater::rateDiscountByAge(const CargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DOCUMENT.DISCOUNTBYAGE", 1.00);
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

double CargoDocumentRater::rateSurchargeByClass(const CargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DOCUMENT.SURCHARGEBYCLASS", 0.95);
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

double CargoDocumentRater::rateLevyForPeril(const CargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DOCUMENT.LEVYFORPERIL", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
