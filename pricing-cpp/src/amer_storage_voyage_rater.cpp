// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageVoyageRater::AmerStorageVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage voyage");
    }
}

double AmerStorageVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageVoyageRater::baseRate(const AmerStorageVoyageInput& in) const {
    const double rate = lookup("AMER_STORAGE_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerStorageVoyageRater::validate(const AmerStorageVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerStorageVoyageRater::rateLevyByClass(const AmerStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_VOYAGE.LEVYBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageVoyageRater::rateBrokerageByRoute(const AmerStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_VOYAGE.BROKERAGEBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageVoyageRater::rateCommissionByAge(const AmerStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_VOYAGE.COMMISSIONBYAGE", 1.10);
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

double AmerStorageVoyageRater::rateBrokerageForPeril(const AmerStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_VOYAGE.BROKERAGEFORPERIL", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageVoyageRater::rateDiscountForPeril(const AmerStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_VOYAGE.DISCOUNTFORPERIL", 1.10);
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

double AmerStorageVoyageRater::rateSurcharge(const AmerStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_VOYAGE.SURCHARGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageVoyageRater::rateExcessForTerm(const AmerStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_VOYAGE.EXCESSFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageVoyageRater::rateReserveForTerm(const AmerStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_VOYAGE.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageVoyageRater::rateDiscountForTerm(const AmerStorageVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_VOYAGE.DISCOUNTFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
