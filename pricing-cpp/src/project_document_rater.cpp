// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectDocumentRater::ProjectDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project document");
    }
}

double ProjectDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectDocumentRater::baseRate(const ProjectDocumentInput& in) const {
    const double rate = lookup("PROJECT_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ProjectDocumentRater::validate(const ProjectDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ProjectDocumentRater::rateReserveForPeril(const ProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DOCUMENT.RESERVEFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDocumentRater::rateBrokerageByClass(const ProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DOCUMENT.BROKERAGEBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDocumentRater::rateLoadingByClass(const ProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DOCUMENT.LOADINGBYCLASS", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectDocumentRater::rateDiscountByClass(const ProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DOCUMENT.DISCOUNTBYCLASS", 0.85);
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

double ProjectDocumentRater::rateExcessByClass(const ProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_DOCUMENT.EXCESSBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
