// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageSettlementRater::IberiaStorageSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage settlement");
    }
}

double IberiaStorageSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageSettlementRater::baseRate(const IberiaStorageSettlementInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaStorageSettlementRater::validate(const IberiaStorageSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaStorageSettlementRater::rateDiscountByRoute(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.DISCOUNTBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSettlementRater::rateSurchargeForTerm(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.SURCHARGEFORTERM", 0.95);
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

double IberiaStorageSettlementRater::rateLoadingByRoute(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.LOADINGBYROUTE", 1.25);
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

double IberiaStorageSettlementRater::rateSurchargeByAge(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.SURCHARGEBYAGE", 0.85);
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

double IberiaStorageSettlementRater::rateDiscountForTerm(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.DISCOUNTFORTERM", 1.10);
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

double IberiaStorageSettlementRater::rateCommissionForPeril(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.COMMISSIONFORPERIL", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSettlementRater::rateBrokerage(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.BROKERAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSettlementRater::rateLoading(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.LOADING", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSettlementRater::rateReserve(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.RESERVE", 0.95);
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

double IberiaStorageSettlementRater::rateExcess(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.EXCESS", 0.85);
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

double IberiaStorageSettlementRater::rateExcessByRoute(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.EXCESSBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSettlementRater::rateDiscount(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.DISCOUNT", 1.10);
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

double IberiaStorageSettlementRater::rateLevyByAge(const IberiaStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SETTLEMENT.LEVYBYAGE", 0.85);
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

}  // namespace qnm::pricing
