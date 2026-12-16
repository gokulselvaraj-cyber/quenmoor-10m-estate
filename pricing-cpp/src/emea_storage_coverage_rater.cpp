// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageCoverageRater::EmeaStorageCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage coverage");
    }
}

double EmeaStorageCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageCoverageRater::baseRate(const EmeaStorageCoverageInput& in) const {
    const double rate = lookup("EMEA_STORAGE_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaStorageCoverageRater::validate(const EmeaStorageCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaStorageCoverageRater::rateLoadingForPeril(const EmeaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_COVERAGE.LOADINGFORPERIL", 0.85);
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

double EmeaStorageCoverageRater::rateLevyForTerm(const EmeaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_COVERAGE.LEVYFORTERM", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCoverageRater::rateLevy(const EmeaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_COVERAGE.LEVY", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageCoverageRater::rateExcess(const EmeaStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_COVERAGE.EXCESS", 1.25);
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

}  // namespace qnm::pricing
