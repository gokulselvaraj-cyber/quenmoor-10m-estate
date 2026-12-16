// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectDocumentRater::GulfProjectDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project document");
    }
}

double GulfProjectDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectDocumentRater::baseRate(const GulfProjectDocumentInput& in) const {
    const double rate = lookup("GULF_PROJECT_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfProjectDocumentRater::validate(const GulfProjectDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double GulfProjectDocumentRater::rateDiscountByRoute(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.DISCOUNTBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectDocumentRater::rateLoadingForPeril(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.LOADINGFORPERIL", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectDocumentRater::rateLoadingByRoute(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.LOADINGBYROUTE", 1.25);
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

double GulfProjectDocumentRater::rateCommissionByClass(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.COMMISSIONBYCLASS", 1.25);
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

double GulfProjectDocumentRater::rateSurchargeForPeril(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectDocumentRater::rateExcessForTerm(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.EXCESSFORTERM", 1.00);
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

double GulfProjectDocumentRater::rateExcess(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.EXCESS", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectDocumentRater::rateCommissionByRoute(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.COMMISSIONBYROUTE", 0.95);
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

double GulfProjectDocumentRater::rateSurchargeByClass(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.SURCHARGEBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectDocumentRater::rateLevyForPeril(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.LEVYFORPERIL", 1.10);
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

double GulfProjectDocumentRater::rateDiscountForTerm(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.DISCOUNTFORTERM", 0.85);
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

double GulfProjectDocumentRater::rateBrokerageForPeril(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.BROKERAGEFORPERIL", 1.10);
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

double GulfProjectDocumentRater::rateReserve(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.RESERVE", 1.00);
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

double GulfProjectDocumentRater::rateBrokerage(const GulfProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_DOCUMENT.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
