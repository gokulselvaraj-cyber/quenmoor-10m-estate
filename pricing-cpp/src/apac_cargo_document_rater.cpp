// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoDocumentRater::ApacCargoDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo document");
    }
}

double ApacCargoDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoDocumentRater::baseRate(const ApacCargoDocumentInput& in) const {
    const double rate = lookup("APAC_CARGO_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacCargoDocumentRater::validate(const ApacCargoDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacCargoDocumentRater::rateDiscountForPeril(const ApacCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DOCUMENT.DISCOUNTFORPERIL", 0.95);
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

double ApacCargoDocumentRater::rateSurcharge(const ApacCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DOCUMENT.SURCHARGE", 1.25);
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

double ApacCargoDocumentRater::rateSurchargeByRoute(const ApacCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DOCUMENT.SURCHARGEBYROUTE", 1.10);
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

double ApacCargoDocumentRater::rateLevyByAge(const ApacCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DOCUMENT.LEVYBYAGE", 1.25);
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

double ApacCargoDocumentRater::rateLoadingByClass(const ApacCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DOCUMENT.LOADINGBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDocumentRater::rateBrokerage(const ApacCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DOCUMENT.BROKERAGE", 1.10);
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

double ApacCargoDocumentRater::rateExcessByRoute(const ApacCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DOCUMENT.EXCESSBYROUTE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDocumentRater::rateBrokerageByRoute(const ApacCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DOCUMENT.BROKERAGEBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
