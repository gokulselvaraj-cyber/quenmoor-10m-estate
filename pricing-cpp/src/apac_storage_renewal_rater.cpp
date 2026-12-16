// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageRenewalRater::ApacStorageRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage renewal");
    }
}

double ApacStorageRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageRenewalRater::baseRate(const ApacStorageRenewalInput& in) const {
    const double rate = lookup("APAC_STORAGE_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacStorageRenewalRater::validate(const ApacStorageRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacStorageRenewalRater::rateLoadingByRoute(const ApacStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RENEWAL.LOADINGBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRenewalRater::rateExcess(const ApacStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RENEWAL.EXCESS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRenewalRater::rateReserveForPeril(const ApacStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RENEWAL.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRenewalRater::rateCommission(const ApacStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RENEWAL.COMMISSION", 1.00);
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

double ApacStorageRenewalRater::rateLevyByAge(const ApacStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RENEWAL.LEVYBYAGE", 1.25);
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

double ApacStorageRenewalRater::rateExcessForTerm(const ApacStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RENEWAL.EXCESSFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRenewalRater::rateExcessByAge(const ApacStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RENEWAL.EXCESSBYAGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRenewalRater::rateDiscountByAge(const ApacStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RENEWAL.DISCOUNTBYAGE", 0.95);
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

double ApacStorageRenewalRater::rateDiscountForTerm(const ApacStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RENEWAL.DISCOUNTFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRenewalRater::rateReserveForTerm(const ApacStorageRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RENEWAL.RESERVEFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
