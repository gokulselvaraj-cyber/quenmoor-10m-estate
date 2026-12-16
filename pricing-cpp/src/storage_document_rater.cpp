// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageDocumentRater::StorageDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage document");
    }
}

double StorageDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageDocumentRater::baseRate(const StorageDocumentInput& in) const {
    const double rate = lookup("STORAGE_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> StorageDocumentRater::validate(const StorageDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double StorageDocumentRater::rateLoadingByRoute(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.LOADINGBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDocumentRater::rateLoadingForPeril(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.LOADINGFORPERIL", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDocumentRater::rateDiscountByRoute(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.DISCOUNTBYROUTE", 1.00);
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

double StorageDocumentRater::rateLoading(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.LOADING", 1.10);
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

double StorageDocumentRater::rateSurchargeForPeril(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.SURCHARGEFORPERIL", 1.10);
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

double StorageDocumentRater::rateBrokerageByRoute(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.BROKERAGEBYROUTE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDocumentRater::rateExcessByClass(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.EXCESSBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDocumentRater::rateSurchargeByRoute(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.SURCHARGEBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDocumentRater::rateDiscountByClass(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.DISCOUNTBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDocumentRater::rateExcessForTerm(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.EXCESSFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageDocumentRater::rateCommissionByRoute(const StorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_DOCUMENT.COMMISSIONBYROUTE", 1.10);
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

}  // namespace qnm::pricing
