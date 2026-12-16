// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageExclusionRater::ApacStorageExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage exclusion");
    }
}

double ApacStorageExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageExclusionRater::baseRate(const ApacStorageExclusionInput& in) const {
    const double rate = lookup("APAC_STORAGE_EXCLUSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacStorageExclusionRater::validate(const ApacStorageExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacStorageExclusionRater::rateBrokerageForPeril(const ApacStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCLUSION.BROKERAGEFORPERIL", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExclusionRater::rateExcessByClass(const ApacStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCLUSION.EXCESSBYCLASS", 0.85);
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

double ApacStorageExclusionRater::rateReserveByAge(const ApacStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCLUSION.RESERVEBYAGE", 0.85);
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

double ApacStorageExclusionRater::rateLoadingForTerm(const ApacStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCLUSION.LOADINGFORTERM", 0.95);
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

double ApacStorageExclusionRater::rateLevyByClass(const ApacStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCLUSION.LEVYBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExclusionRater::rateDiscountByAge(const ApacStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCLUSION.DISCOUNTBYAGE", 1.25);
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

double ApacStorageExclusionRater::rateLoadingByAge(const ApacStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCLUSION.LOADINGBYAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExclusionRater::rateSurcharge(const ApacStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCLUSION.SURCHARGE", 1.25);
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

double ApacStorageExclusionRater::rateLevyForTerm(const ApacStorageExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCLUSION.LEVYFORTERM", 0.85);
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

}  // namespace qnm::pricing
