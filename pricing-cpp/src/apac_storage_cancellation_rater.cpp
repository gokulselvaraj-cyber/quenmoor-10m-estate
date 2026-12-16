// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageCancellationRater::ApacStorageCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage cancellation");
    }
}

double ApacStorageCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageCancellationRater::baseRate(const ApacStorageCancellationInput& in) const {
    const double rate = lookup("APAC_STORAGE_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacStorageCancellationRater::validate(const ApacStorageCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacStorageCancellationRater::rateBrokerage(const ApacStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CANCELLATION.BROKERAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCancellationRater::rateCommission(const ApacStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CANCELLATION.COMMISSION", 0.85);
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

double ApacStorageCancellationRater::rateExcessForPeril(const ApacStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CANCELLATION.EXCESSFORPERIL", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCancellationRater::rateSurchargeForTerm(const ApacStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CANCELLATION.SURCHARGEFORTERM", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCancellationRater::rateLevyForPeril(const ApacStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CANCELLATION.LEVYFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCancellationRater::rateBrokerageForTerm(const ApacStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CANCELLATION.BROKERAGEFORTERM", 1.25);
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

double ApacStorageCancellationRater::rateReserveByRoute(const ApacStorageCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CANCELLATION.RESERVEBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
