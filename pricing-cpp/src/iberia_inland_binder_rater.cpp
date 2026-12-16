// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandBinderRater::IberiaInlandBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland binder");
    }
}

double IberiaInlandBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandBinderRater::baseRate(const IberiaInlandBinderInput& in) const {
    const double rate = lookup("IBERIA_INLAND_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaInlandBinderRater::validate(const IberiaInlandBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaInlandBinderRater::rateSurchargeForTerm(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.SURCHARGEFORTERM", 1.00);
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

double IberiaInlandBinderRater::rateDiscountByClass(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.DISCOUNTBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandBinderRater::rateSurchargeByAge(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.SURCHARGEBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandBinderRater::rateBrokerageForPeril(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.BROKERAGEFORPERIL", 1.25);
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

double IberiaInlandBinderRater::rateCommissionByAge(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.COMMISSIONBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandBinderRater::rateDiscount(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.DISCOUNT", 1.25);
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

double IberiaInlandBinderRater::rateCommissionForPeril(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.COMMISSIONFORPERIL", 1.00);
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

double IberiaInlandBinderRater::rateBrokerageForTerm(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.BROKERAGEFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandBinderRater::rateLevyByAge(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.LEVYBYAGE", 0.95);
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

double IberiaInlandBinderRater::rateBrokerageByAge(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.BROKERAGEBYAGE", 0.95);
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

double IberiaInlandBinderRater::rateLevyByClass(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.LEVYBYCLASS", 1.25);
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

double IberiaInlandBinderRater::rateLoading(const IberiaInlandBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_BINDER.LOADING", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
