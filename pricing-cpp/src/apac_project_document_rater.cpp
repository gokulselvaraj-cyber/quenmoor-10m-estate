// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectDocumentRater::ApacProjectDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project document");
    }
}

double ApacProjectDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectDocumentRater::baseRate(const ApacProjectDocumentInput& in) const {
    const double rate = lookup("APAC_PROJECT_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacProjectDocumentRater::validate(const ApacProjectDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacProjectDocumentRater::rateDiscountByAge(const ApacProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DOCUMENT.DISCOUNTBYAGE", 1.00);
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

double ApacProjectDocumentRater::rateExcessByRoute(const ApacProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DOCUMENT.EXCESSBYROUTE", 1.10);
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

double ApacProjectDocumentRater::rateReserve(const ApacProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DOCUMENT.RESERVE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDocumentRater::rateLoadingForPeril(const ApacProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DOCUMENT.LOADINGFORPERIL", 1.10);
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

}  // namespace qnm::pricing
