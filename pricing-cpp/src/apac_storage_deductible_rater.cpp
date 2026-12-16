// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageDeductibleRater::ApacStorageDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage deductible");
    }
}

double ApacStorageDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageDeductibleRater::baseRate(const ApacStorageDeductibleInput& in) const {
    const double rate = lookup("APAC_STORAGE_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacStorageDeductibleRater::validate(const ApacStorageDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacStorageDeductibleRater::rateCommissionForTerm(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.COMMISSIONFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDeductibleRater::rateExcess(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.EXCESS", 1.10);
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

double ApacStorageDeductibleRater::rateSurcharge(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.SURCHARGE", 0.95);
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

double ApacStorageDeductibleRater::rateLoading(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.LOADING", 0.85);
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

double ApacStorageDeductibleRater::rateExcessByRoute(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.EXCESSBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDeductibleRater::rateDiscountForTerm(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.DISCOUNTFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDeductibleRater::rateSurchargeByRoute(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.SURCHARGEBYROUTE", 1.10);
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

double ApacStorageDeductibleRater::rateReserveByAge(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.RESERVEBYAGE", 1.00);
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

double ApacStorageDeductibleRater::rateReserveByRoute(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.RESERVEBYROUTE", 1.10);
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

double ApacStorageDeductibleRater::rateDiscountForPeril(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.DISCOUNTFORPERIL", 0.85);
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

double ApacStorageDeductibleRater::rateLevy(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.LEVY", 0.85);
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

double ApacStorageDeductibleRater::rateLoadingByRoute(const ApacStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEDUCTIBLE.LOADINGBYROUTE", 1.00);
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

}  // namespace qnm::pricing
