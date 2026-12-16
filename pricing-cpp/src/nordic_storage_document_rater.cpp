// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageDocumentRater::NordicStorageDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage document");
    }
}

double NordicStorageDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageDocumentRater::baseRate(const NordicStorageDocumentInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicStorageDocumentRater::validate(const NordicStorageDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicStorageDocumentRater::rateLevyForTerm(const NordicStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DOCUMENT.LEVYFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDocumentRater::rateSurchargeByClass(const NordicStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DOCUMENT.SURCHARGEBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDocumentRater::rateBrokerage(const NordicStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DOCUMENT.BROKERAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDocumentRater::rateExcess(const NordicStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DOCUMENT.EXCESS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDocumentRater::rateSurchargeForTerm(const NordicStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DOCUMENT.SURCHARGEFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDocumentRater::rateExcessByRoute(const NordicStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DOCUMENT.EXCESSBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDocumentRater::rateBrokerageByRoute(const NordicStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DOCUMENT.BROKERAGEBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDocumentRater::rateReserve(const NordicStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DOCUMENT.RESERVE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageDocumentRater::rateLevyByRoute(const NordicStorageDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_DOCUMENT.LEVYBYROUTE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
