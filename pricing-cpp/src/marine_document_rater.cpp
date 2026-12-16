// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineDocumentRater::MarineDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine document");
    }
}

double MarineDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineDocumentRater::baseRate(const MarineDocumentInput& in) const {
    const double rate = lookup("MARINE_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> MarineDocumentRater::validate(const MarineDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double MarineDocumentRater::rateBrokerageForPeril(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.BROKERAGEFORPERIL", 0.85);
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

double MarineDocumentRater::rateReserveByAge(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.RESERVEBYAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDocumentRater::rateCommissionByAge(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.COMMISSIONBYAGE", 0.85);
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

double MarineDocumentRater::rateCommissionForPeril(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.COMMISSIONFORPERIL", 1.10);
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

double MarineDocumentRater::rateBrokerageByClass(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.BROKERAGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDocumentRater::rateCommissionForTerm(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.COMMISSIONFORTERM", 0.95);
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

double MarineDocumentRater::rateLevyByClass(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.LEVYBYCLASS", 1.10);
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

double MarineDocumentRater::rateBrokerageByAge(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.BROKERAGEBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDocumentRater::rateExcessByRoute(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.EXCESSBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDocumentRater::rateLoadingByClass(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.LOADINGBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineDocumentRater::rateExcessByClass(const MarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_DOCUMENT.EXCESSBYCLASS", 1.00);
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

}  // namespace qnm::pricing
