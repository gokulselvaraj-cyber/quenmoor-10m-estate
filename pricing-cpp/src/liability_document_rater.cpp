// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityDocumentRater::LiabilityDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability document");
    }
}

double LiabilityDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityDocumentRater::baseRate(const LiabilityDocumentInput& in) const {
    const double rate = lookup("LIABILITY_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> LiabilityDocumentRater::validate(const LiabilityDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double LiabilityDocumentRater::rateExcessByClass(const LiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DOCUMENT.EXCESSBYCLASS", 1.25);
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

double LiabilityDocumentRater::rateCommissionForPeril(const LiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DOCUMENT.COMMISSIONFORPERIL", 0.85);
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

double LiabilityDocumentRater::rateBrokerageByRoute(const LiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DOCUMENT.BROKERAGEBYROUTE", 0.95);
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

double LiabilityDocumentRater::rateLoadingByClass(const LiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DOCUMENT.LOADINGBYCLASS", 1.25);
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

double LiabilityDocumentRater::rateCommissionForTerm(const LiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DOCUMENT.COMMISSIONFORTERM", 1.00);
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

double LiabilityDocumentRater::rateReserveForTerm(const LiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DOCUMENT.RESERVEFORTERM", 0.85);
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

double LiabilityDocumentRater::rateCommissionByRoute(const LiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DOCUMENT.COMMISSIONBYROUTE", 0.95);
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

double LiabilityDocumentRater::rateDiscountByAge(const LiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DOCUMENT.DISCOUNTBYAGE", 1.25);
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

double LiabilityDocumentRater::rateDiscount(const LiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DOCUMENT.DISCOUNT", 1.10);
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

double LiabilityDocumentRater::rateDiscountForTerm(const LiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_DOCUMENT.DISCOUNTFORTERM", 1.10);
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

}  // namespace qnm::pricing
