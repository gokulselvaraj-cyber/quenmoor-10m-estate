// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitDocumentRater::GulfTransitDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit document");
    }
}

double GulfTransitDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitDocumentRater::baseRate(const GulfTransitDocumentInput& in) const {
    const double rate = lookup("GULF_TRANSIT_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfTransitDocumentRater::validate(const GulfTransitDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double GulfTransitDocumentRater::rateCommissionByAge(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.COMMISSIONBYAGE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitDocumentRater::rateReserveByClass(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.RESERVEBYCLASS", 1.00);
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

double GulfTransitDocumentRater::rateDiscountByClass(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.DISCOUNTBYCLASS", 0.95);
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

double GulfTransitDocumentRater::rateLevyByRoute(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.LEVYBYROUTE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitDocumentRater::rateExcessForTerm(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.EXCESSFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitDocumentRater::rateSurcharge(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.SURCHARGE", 0.85);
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

double GulfTransitDocumentRater::rateReserveForPeril(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.RESERVEFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitDocumentRater::rateBrokerageForPeril(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.BROKERAGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitDocumentRater::rateSurchargeByRoute(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.SURCHARGEBYROUTE", 1.10);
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

double GulfTransitDocumentRater::rateLevyForPeril(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.LEVYFORPERIL", 0.95);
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

double GulfTransitDocumentRater::rateLevyByClass(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.LEVYBYCLASS", 0.95);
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

double GulfTransitDocumentRater::rateLoading(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.LOADING", 1.10);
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

double GulfTransitDocumentRater::rateLevyForTerm(const GulfTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_DOCUMENT.LEVYFORTERM", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
