// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerDocumentRater::AmerBrokerDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker document");
    }
}

double AmerBrokerDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerDocumentRater::baseRate(const AmerBrokerDocumentInput& in) const {
    const double rate = lookup("AMER_BROKER_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerBrokerDocumentRater::validate(const AmerBrokerDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double AmerBrokerDocumentRater::rateReserveByRoute(const AmerBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DOCUMENT.RESERVEBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDocumentRater::rateBrokerageByRoute(const AmerBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DOCUMENT.BROKERAGEBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDocumentRater::rateExcessByAge(const AmerBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DOCUMENT.EXCESSBYAGE", 1.10);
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

double AmerBrokerDocumentRater::rateCommissionByClass(const AmerBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DOCUMENT.COMMISSIONBYCLASS", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDocumentRater::rateCommissionByAge(const AmerBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DOCUMENT.COMMISSIONBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDocumentRater::rateCommission(const AmerBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DOCUMENT.COMMISSION", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerDocumentRater::rateLoadingForTerm(const AmerBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DOCUMENT.LOADINGFORTERM", 1.25);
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

double AmerBrokerDocumentRater::rateDiscountForPeril(const AmerBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_DOCUMENT.DISCOUNTFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
