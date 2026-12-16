// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityDocumentRater::EmeaLiabilityDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability document");
    }
}

double EmeaLiabilityDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityDocumentRater::baseRate(const EmeaLiabilityDocumentInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityDocumentRater::validate(const EmeaLiabilityDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaLiabilityDocumentRater::rateDiscount(const EmeaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DOCUMENT.DISCOUNT", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDocumentRater::rateDiscountByAge(const EmeaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DOCUMENT.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDocumentRater::rateExcess(const EmeaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DOCUMENT.EXCESS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDocumentRater::rateLoadingByClass(const EmeaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DOCUMENT.LOADINGBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDocumentRater::rateLevyForTerm(const EmeaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DOCUMENT.LEVYFORTERM", 1.10);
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

double EmeaLiabilityDocumentRater::rateCommissionByAge(const EmeaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DOCUMENT.COMMISSIONBYAGE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDocumentRater::rateSurchargeForTerm(const EmeaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DOCUMENT.SURCHARGEFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDocumentRater::rateBrokerageByClass(const EmeaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DOCUMENT.BROKERAGEBYCLASS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDocumentRater::rateLevyByAge(const EmeaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DOCUMENT.LEVYBYAGE", 0.95);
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

}  // namespace qnm::pricing
