// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerDocumentRater::NordicBrokerDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker document");
    }
}

double NordicBrokerDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerDocumentRater::baseRate(const NordicBrokerDocumentInput& in) const {
    const double rate = lookup("NORDIC_BROKER_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicBrokerDocumentRater::validate(const NordicBrokerDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double NordicBrokerDocumentRater::rateReserveForTerm(const NordicBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DOCUMENT.RESERVEFORTERM", 1.10);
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

double NordicBrokerDocumentRater::rateExcess(const NordicBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DOCUMENT.EXCESS", 1.25);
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

double NordicBrokerDocumentRater::rateLoadingByClass(const NordicBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DOCUMENT.LOADINGBYCLASS", 1.10);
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

double NordicBrokerDocumentRater::rateLoadingByAge(const NordicBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DOCUMENT.LOADINGBYAGE", 1.00);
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

double NordicBrokerDocumentRater::rateCommissionByAge(const NordicBrokerDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_DOCUMENT.COMMISSIONBYAGE", 1.00);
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

}  // namespace qnm::pricing
