// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageDocumentRater::AmerStorageDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage document");
    }
}

double AmerStorageDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageDocumentRater::baseRate(const AmerStorageDocumentInput& in) const {
    const double rate = lookup("AMER_STORAGE_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerStorageDocumentRater::validate(const AmerStorageDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerStorageDocumentRater::rateExcessForTerm(const AmerStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DOCUMENT.EXCESSFORTERM", 0.85);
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

double AmerStorageDocumentRater::rateLoadingByRoute(const AmerStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DOCUMENT.LOADINGBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDocumentRater::rateCommission(const AmerStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DOCUMENT.COMMISSION", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDocumentRater::rateExcessByRoute(const AmerStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DOCUMENT.EXCESSBYROUTE", 1.00);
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

double AmerStorageDocumentRater::rateSurchargeForPeril(const AmerStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DOCUMENT.SURCHARGEFORPERIL", 1.00);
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

double AmerStorageDocumentRater::rateReserve(const AmerStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DOCUMENT.RESERVE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDocumentRater::rateDiscountByRoute(const AmerStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DOCUMENT.DISCOUNTBYROUTE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDocumentRater::rateDiscountByAge(const AmerStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DOCUMENT.DISCOUNTBYAGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDocumentRater::rateCommissionForPeril(const AmerStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DOCUMENT.COMMISSIONFORPERIL", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDocumentRater::rateLevyForTerm(const AmerStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DOCUMENT.LEVYFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
