// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityDocumentRater::NordicLiabilityDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability document");
    }
}

double NordicLiabilityDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityDocumentRater::baseRate(const NordicLiabilityDocumentInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicLiabilityDocumentRater::validate(const NordicLiabilityDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double NordicLiabilityDocumentRater::rateDiscountByAge(const NordicLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DOCUMENT.DISCOUNTBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDocumentRater::rateReserveForTerm(const NordicLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DOCUMENT.RESERVEFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDocumentRater::rateBrokerageByAge(const NordicLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DOCUMENT.BROKERAGEBYAGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDocumentRater::rateExcessForPeril(const NordicLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DOCUMENT.EXCESSFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDocumentRater::rateSurchargeForPeril(const NordicLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DOCUMENT.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityDocumentRater::rateLevyByRoute(const NordicLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_DOCUMENT.LEVYBYROUTE", 0.85);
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

}  // namespace qnm::pricing
