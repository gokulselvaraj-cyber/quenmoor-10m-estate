// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitDocumentRater::IberiaTransitDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit document");
    }
}

double IberiaTransitDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitDocumentRater::baseRate(const IberiaTransitDocumentInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaTransitDocumentRater::validate(const IberiaTransitDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaTransitDocumentRater::rateLevyByClass(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.LEVYBYCLASS", 0.85);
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

double IberiaTransitDocumentRater::rateLevyForTerm(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.LEVYFORTERM", 1.00);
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

double IberiaTransitDocumentRater::rateReserveByAge(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.RESERVEBYAGE", 0.95);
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

double IberiaTransitDocumentRater::rateSurchargeByClass(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.SURCHARGEBYCLASS", 1.10);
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

double IberiaTransitDocumentRater::rateSurchargeByRoute(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.SURCHARGEBYROUTE", 0.85);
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

double IberiaTransitDocumentRater::rateLoadingForPeril(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.LOADINGFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDocumentRater::rateLoadingByClass(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.LOADINGBYCLASS", 0.85);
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

double IberiaTransitDocumentRater::rateCommissionByClass(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.COMMISSIONBYCLASS", 1.10);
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

double IberiaTransitDocumentRater::rateReserve(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.RESERVE", 1.00);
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

double IberiaTransitDocumentRater::rateDiscountForPeril(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.DISCOUNTFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDocumentRater::rateBrokerageByRoute(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.BROKERAGEBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitDocumentRater::rateDiscount(const IberiaTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_DOCUMENT.DISCOUNT", 1.00);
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

}  // namespace qnm::pricing
