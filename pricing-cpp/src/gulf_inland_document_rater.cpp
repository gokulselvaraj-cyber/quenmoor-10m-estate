// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandDocumentRater::GulfInlandDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland document");
    }
}

double GulfInlandDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandDocumentRater::baseRate(const GulfInlandDocumentInput& in) const {
    const double rate = lookup("GULF_INLAND_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfInlandDocumentRater::validate(const GulfInlandDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfInlandDocumentRater::rateLevyByAge(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.LEVYBYAGE", 0.95);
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

double GulfInlandDocumentRater::rateBrokerageByClass(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.BROKERAGEBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDocumentRater::rateExcessByRoute(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.EXCESSBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDocumentRater::rateExcessForTerm(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.EXCESSFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDocumentRater::rateBrokerageByAge(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.BROKERAGEBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDocumentRater::rateLoadingByAge(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.LOADINGBYAGE", 1.25);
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

double GulfInlandDocumentRater::rateLevy(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.LEVY", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDocumentRater::rateCommissionByClass(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.COMMISSIONBYCLASS", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDocumentRater::rateCommission(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.COMMISSION", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDocumentRater::rateDiscountForPeril(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDocumentRater::rateSurchargeForPeril(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.SURCHARGEFORPERIL", 1.00);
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

double GulfInlandDocumentRater::rateExcess(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.EXCESS", 1.25);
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

double GulfInlandDocumentRater::rateLoadingForPeril(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.LOADINGFORPERIL", 0.95);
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

double GulfInlandDocumentRater::rateReserveByClass(const GulfInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DOCUMENT.RESERVEBYCLASS", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
