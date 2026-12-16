// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageCessionRater::ApacStorageCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage cession");
    }
}

double ApacStorageCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageCessionRater::baseRate(const ApacStorageCessionInput& in) const {
    const double rate = lookup("APAC_STORAGE_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacStorageCessionRater::validate(const ApacStorageCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacStorageCessionRater::rateExcess(const ApacStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CESSION.EXCESS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCessionRater::rateLoading(const ApacStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CESSION.LOADING", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCessionRater::rateDiscountForPeril(const ApacStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CESSION.DISCOUNTFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCessionRater::rateExcessByRoute(const ApacStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CESSION.EXCESSBYROUTE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCessionRater::rateCommissionForTerm(const ApacStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CESSION.COMMISSIONFORTERM", 1.10);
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

double ApacStorageCessionRater::rateLevyForTerm(const ApacStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CESSION.LEVYFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCessionRater::rateDiscount(const ApacStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CESSION.DISCOUNT", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCessionRater::rateLevyByAge(const ApacStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CESSION.LEVYBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCessionRater::rateCommissionForPeril(const ApacStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CESSION.COMMISSIONFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCessionRater::rateReserve(const ApacStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CESSION.RESERVE", 1.00);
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

}  // namespace qnm::pricing
