// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetDocumentRater::GulfFleetDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet document");
    }
}

double GulfFleetDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetDocumentRater::baseRate(const GulfFleetDocumentInput& in) const {
    const double rate = lookup("GULF_FLEET_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> GulfFleetDocumentRater::validate(const GulfFleetDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfFleetDocumentRater::rateBrokerageByRoute(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.BROKERAGEBYROUTE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDocumentRater::rateLevyForTerm(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.LEVYFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDocumentRater::rateLoadingByAge(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.LOADINGBYAGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDocumentRater::rateCommission(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.COMMISSION", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDocumentRater::rateDiscountByRoute(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.DISCOUNTBYROUTE", 0.95);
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

double GulfFleetDocumentRater::rateCommissionByAge(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.COMMISSIONBYAGE", 0.95);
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

double GulfFleetDocumentRater::rateExcessByClass(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.EXCESSBYCLASS", 0.95);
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

double GulfFleetDocumentRater::rateDiscount(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.DISCOUNT", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDocumentRater::rateReserveByRoute(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.RESERVEBYROUTE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDocumentRater::rateCommissionByClass(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.COMMISSIONBYCLASS", 1.25);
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

double GulfFleetDocumentRater::rateSurchargeForTerm(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.SURCHARGEFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDocumentRater::rateSurchargeByClass(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.SURCHARGEBYCLASS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetDocumentRater::rateSurcharge(const GulfFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_DOCUMENT.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
