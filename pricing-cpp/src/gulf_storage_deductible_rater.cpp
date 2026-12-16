// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageDeductibleRater::GulfStorageDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage deductible");
    }
}

double GulfStorageDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageDeductibleRater::baseRate(const GulfStorageDeductibleInput& in) const {
    const double rate = lookup("GULF_STORAGE_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfStorageDeductibleRater::validate(const GulfStorageDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double GulfStorageDeductibleRater::rateSurchargeForPeril(const GulfStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_DEDUCTIBLE.SURCHARGEFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageDeductibleRater::rateCommissionForPeril(const GulfStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_DEDUCTIBLE.COMMISSIONFORPERIL", 0.85);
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

double GulfStorageDeductibleRater::rateReserveByClass(const GulfStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_DEDUCTIBLE.RESERVEBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageDeductibleRater::rateLevyByClass(const GulfStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_DEDUCTIBLE.LEVYBYCLASS", 1.00);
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

double GulfStorageDeductibleRater::rateLevyForTerm(const GulfStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_DEDUCTIBLE.LEVYFORTERM", 1.25);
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

double GulfStorageDeductibleRater::rateBrokerage(const GulfStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_DEDUCTIBLE.BROKERAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageDeductibleRater::rateExcessByAge(const GulfStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_DEDUCTIBLE.EXCESSBYAGE", 1.25);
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

double GulfStorageDeductibleRater::rateLevyByRoute(const GulfStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_DEDUCTIBLE.LEVYBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageDeductibleRater::rateReserveByRoute(const GulfStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_DEDUCTIBLE.RESERVEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
