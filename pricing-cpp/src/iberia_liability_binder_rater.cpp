// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityBinderRater::IberiaLiabilityBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability binder");
    }
}

double IberiaLiabilityBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityBinderRater::baseRate(const IberiaLiabilityBinderInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaLiabilityBinderRater::validate(const IberiaLiabilityBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double IberiaLiabilityBinderRater::rateExcessByAge(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.EXCESSBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBinderRater::rateBrokerageForPeril(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.BROKERAGEFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBinderRater::rateLevyByClass(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.LEVYBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBinderRater::rateLoadingByAge(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.LOADINGBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBinderRater::rateDiscount(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.DISCOUNT", 0.85);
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

double IberiaLiabilityBinderRater::rateSurchargeByClass(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.SURCHARGEBYCLASS", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBinderRater::rateLoadingByClass(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.LOADINGBYCLASS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBinderRater::rateLoading(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.LOADING", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBinderRater::rateReserveForPeril(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.RESERVEFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBinderRater::rateDiscountByClass(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.DISCOUNTBYCLASS", 0.95);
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

double IberiaLiabilityBinderRater::rateLevyByAge(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.LEVYBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityBinderRater::rateExcess(const IberiaLiabilityBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_BINDER.EXCESS", 1.25);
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

}  // namespace qnm::pricing
