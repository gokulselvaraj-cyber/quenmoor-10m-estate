// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageCoverageRater::NordicStorageCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage coverage");
    }
}

double NordicStorageCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageCoverageRater::baseRate(const NordicStorageCoverageInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicStorageCoverageRater::validate(const NordicStorageCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicStorageCoverageRater::rateExcess(const NordicStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COVERAGE.EXCESS", 1.10);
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

double NordicStorageCoverageRater::rateLevyByAge(const NordicStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COVERAGE.LEVYBYAGE", 1.25);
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

double NordicStorageCoverageRater::rateCommissionForTerm(const NordicStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COVERAGE.COMMISSIONFORTERM", 1.00);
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

double NordicStorageCoverageRater::rateBrokerageForPeril(const NordicStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COVERAGE.BROKERAGEFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCoverageRater::rateSurchargeForTerm(const NordicStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COVERAGE.SURCHARGEFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageCoverageRater::rateReserveForPeril(const NordicStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COVERAGE.RESERVEFORPERIL", 0.85);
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

double NordicStorageCoverageRater::rateLoadingForPeril(const NordicStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COVERAGE.LOADINGFORPERIL", 1.10);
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

double NordicStorageCoverageRater::rateBrokerage(const NordicStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COVERAGE.BROKERAGE", 1.25);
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

double NordicStorageCoverageRater::rateBrokerageByAge(const NordicStorageCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_COVERAGE.BROKERAGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
