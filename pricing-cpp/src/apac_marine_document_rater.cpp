// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineDocumentRater::ApacMarineDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine document");
    }
}

double ApacMarineDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineDocumentRater::baseRate(const ApacMarineDocumentInput& in) const {
    const double rate = lookup("APAC_MARINE_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacMarineDocumentRater::validate(const ApacMarineDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacMarineDocumentRater::rateLevy(const ApacMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DOCUMENT.LEVY", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineDocumentRater::rateLevyByRoute(const ApacMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DOCUMENT.LEVYBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineDocumentRater::rateLoadingForTerm(const ApacMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DOCUMENT.LOADINGFORTERM", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineDocumentRater::rateExcessForPeril(const ApacMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DOCUMENT.EXCESSFORPERIL", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineDocumentRater::rateBrokerageByClass(const ApacMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DOCUMENT.BROKERAGEBYCLASS", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineDocumentRater::rateCommissionByClass(const ApacMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DOCUMENT.COMMISSIONBYCLASS", 1.10);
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

double ApacMarineDocumentRater::rateDiscountForPeril(const ApacMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_DOCUMENT.DISCOUNTFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
