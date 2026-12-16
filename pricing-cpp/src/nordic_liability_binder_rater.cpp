// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityBinderRater::NordicLiabilityBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability binder");
    }
}

double NordicLiabilityBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityBinderRater::baseRate(const NordicLiabilityBinderInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_BINDER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicLiabilityBinderRater::validate(const NordicLiabilityBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicLiabilityBinderRater::rateCommissionByClass(const NordicLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BINDER.COMMISSIONBYCLASS", 0.95);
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

double NordicLiabilityBinderRater::rateLoading(const NordicLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BINDER.LOADING", 0.95);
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

double NordicLiabilityBinderRater::rateDiscountByRoute(const NordicLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BINDER.DISCOUNTBYROUTE", 1.10);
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

double NordicLiabilityBinderRater::rateSurcharge(const NordicLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BINDER.SURCHARGE", 1.10);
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

double NordicLiabilityBinderRater::rateReserveByAge(const NordicLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BINDER.RESERVEBYAGE", 1.10);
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

double NordicLiabilityBinderRater::rateBrokerageForTerm(const NordicLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BINDER.BROKERAGEFORTERM", 1.00);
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

double NordicLiabilityBinderRater::rateReserve(const NordicLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BINDER.RESERVE", 1.00);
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

double NordicLiabilityBinderRater::rateCommission(const NordicLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BINDER.COMMISSION", 1.10);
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

double NordicLiabilityBinderRater::rateExcessForPeril(const NordicLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BINDER.EXCESSFORPERIL", 1.00);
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

double NordicLiabilityBinderRater::rateBrokerageForPeril(const NordicLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BINDER.BROKERAGEFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
