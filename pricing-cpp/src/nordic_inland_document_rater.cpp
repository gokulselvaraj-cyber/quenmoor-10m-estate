// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandDocumentRater::NordicInlandDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland document");
    }
}

double NordicInlandDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandDocumentRater::baseRate(const NordicInlandDocumentInput& in) const {
    const double rate = lookup("NORDIC_INLAND_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicInlandDocumentRater::validate(const NordicInlandDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicInlandDocumentRater::rateLoadingByClass(const NordicInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DOCUMENT.LOADINGBYCLASS", 1.00);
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

double NordicInlandDocumentRater::rateSurchargeForPeril(const NordicInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DOCUMENT.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandDocumentRater::rateLoadingForTerm(const NordicInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DOCUMENT.LOADINGFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandDocumentRater::rateBrokerageByRoute(const NordicInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DOCUMENT.BROKERAGEBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandDocumentRater::rateReserveForPeril(const NordicInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DOCUMENT.RESERVEFORPERIL", 0.85);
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

double NordicInlandDocumentRater::rateLoadingForPeril(const NordicInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_DOCUMENT.LOADINGFORPERIL", 1.10);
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

}  // namespace qnm::pricing
