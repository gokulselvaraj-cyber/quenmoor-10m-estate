// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageLedgerRater::StorageLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage ledger");
    }
}

double StorageLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageLedgerRater::baseRate(const StorageLedgerInput& in) const {
    const double rate = lookup("STORAGE_LEDGER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> StorageLedgerRater::validate(const StorageLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double StorageLedgerRater::rateLevyByAge(const StorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LEDGER.LEVYBYAGE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLedgerRater::rateReserveForTerm(const StorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LEDGER.RESERVEFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLedgerRater::rateDiscount(const StorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LEDGER.DISCOUNT", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLedgerRater::rateLevy(const StorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LEDGER.LEVY", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLedgerRater::rateLoadingByRoute(const StorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LEDGER.LOADINGBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLedgerRater::rateDiscountByAge(const StorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LEDGER.DISCOUNTBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLedgerRater::rateExcessByClass(const StorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LEDGER.EXCESSBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLedgerRater::rateSurchargeForPeril(const StorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LEDGER.SURCHARGEFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageLedgerRater::rateExcessByAge(const StorageLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_LEDGER.EXCESSBYAGE", 0.85);
    if (in.container_count > 50000) {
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
