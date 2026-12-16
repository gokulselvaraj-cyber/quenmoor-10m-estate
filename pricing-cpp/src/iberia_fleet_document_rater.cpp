// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetDocumentRater::IberiaFleetDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet document");
    }
}

double IberiaFleetDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetDocumentRater::baseRate(const IberiaFleetDocumentInput& in) const {
    const double rate = lookup("IBERIA_FLEET_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaFleetDocumentRater::validate(const IberiaFleetDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double IberiaFleetDocumentRater::rateDiscountForPeril(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.DISCOUNTFORPERIL", 1.25);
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

double IberiaFleetDocumentRater::rateLoadingForPeril(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.LOADINGFORPERIL", 0.95);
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

double IberiaFleetDocumentRater::rateExcessForTerm(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.EXCESSFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDocumentRater::rateReserve(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.RESERVE", 1.10);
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

double IberiaFleetDocumentRater::rateCommissionByClass(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.COMMISSIONBYCLASS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDocumentRater::rateReserveByAge(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.RESERVEBYAGE", 1.10);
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

double IberiaFleetDocumentRater::rateExcessByRoute(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.EXCESSBYROUTE", 0.95);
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

double IberiaFleetDocumentRater::rateLoadingByAge(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.LOADINGBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDocumentRater::rateReserveForPeril(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.RESERVEFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDocumentRater::rateLevyForTerm(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.LEVYFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetDocumentRater::rateDiscount(const IberiaFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_DOCUMENT.DISCOUNT", 0.95);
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

}  // namespace qnm::pricing
