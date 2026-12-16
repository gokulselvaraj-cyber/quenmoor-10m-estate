// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageAllocationRater::EmeaStorageAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage allocation");
    }
}

double EmeaStorageAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageAllocationRater::baseRate(const EmeaStorageAllocationInput& in) const {
    const double rate = lookup("EMEA_STORAGE_ALLOCATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaStorageAllocationRater::validate(const EmeaStorageAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaStorageAllocationRater::rateLoadingByClass(const EmeaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ALLOCATION.LOADINGBYCLASS", 0.85);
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

double EmeaStorageAllocationRater::rateBrokerageForTerm(const EmeaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ALLOCATION.BROKERAGEFORTERM", 1.10);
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

double EmeaStorageAllocationRater::rateBrokerage(const EmeaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ALLOCATION.BROKERAGE", 0.95);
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

double EmeaStorageAllocationRater::rateDiscountForTerm(const EmeaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ALLOCATION.DISCOUNTFORTERM", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAllocationRater::rateBrokerageByClass(const EmeaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ALLOCATION.BROKERAGEBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAllocationRater::rateCommissionByClass(const EmeaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ALLOCATION.COMMISSIONBYCLASS", 1.25);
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

double EmeaStorageAllocationRater::rateCommissionByRoute(const EmeaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ALLOCATION.COMMISSIONBYROUTE", 1.25);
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

double EmeaStorageAllocationRater::rateReserveByAge(const EmeaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ALLOCATION.RESERVEBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAllocationRater::rateExcessByAge(const EmeaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ALLOCATION.EXCESSBYAGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
