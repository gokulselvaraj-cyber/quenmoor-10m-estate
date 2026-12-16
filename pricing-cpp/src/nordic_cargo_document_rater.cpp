// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoDocumentRater::NordicCargoDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo document");
    }
}

double NordicCargoDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoDocumentRater::baseRate(const NordicCargoDocumentInput& in) const {
    const double rate = lookup("NORDIC_CARGO_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicCargoDocumentRater::validate(const NordicCargoDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicCargoDocumentRater::rateCommissionForPeril(const NordicCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DOCUMENT.COMMISSIONFORPERIL", 0.85);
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

double NordicCargoDocumentRater::rateExcessByClass(const NordicCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DOCUMENT.EXCESSBYCLASS", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDocumentRater::rateCommission(const NordicCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DOCUMENT.COMMISSION", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDocumentRater::rateBrokerageByClass(const NordicCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DOCUMENT.BROKERAGEBYCLASS", 1.00);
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

double NordicCargoDocumentRater::rateDiscount(const NordicCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DOCUMENT.DISCOUNT", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDocumentRater::rateLoadingByClass(const NordicCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DOCUMENT.LOADINGBYCLASS", 0.85);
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

double NordicCargoDocumentRater::rateSurchargeForPeril(const NordicCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DOCUMENT.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDocumentRater::rateDiscountByClass(const NordicCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DOCUMENT.DISCOUNTBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDocumentRater::rateLevyForPeril(const NordicCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DOCUMENT.LEVYFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoDocumentRater::rateLoading(const NordicCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_DOCUMENT.LOADING", 1.10);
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

}  // namespace qnm::pricing
