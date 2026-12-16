// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullBinderRater::HullBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull binder");
    }
}

double HullBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullBinderRater::baseRate(const HullBinderInput& in) const {
    const double rate = lookup("HULL_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> HullBinderRater::validate(const HullBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double HullBinderRater::rateBrokerageForPeril(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.BROKERAGEFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullBinderRater::rateBrokerageByAge(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.BROKERAGEBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullBinderRater::rateExcessByClass(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.EXCESSBYCLASS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullBinderRater::rateLoadingForPeril(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.LOADINGFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullBinderRater::rateCommissionByClass(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.COMMISSIONBYCLASS", 1.00);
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

double HullBinderRater::rateLoadingByAge(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.LOADINGBYAGE", 1.10);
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

double HullBinderRater::rateLevy(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.LEVY", 1.10);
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

double HullBinderRater::rateSurchargeByClass(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.SURCHARGEBYCLASS", 0.95);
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

double HullBinderRater::rateExcessByAge(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.EXCESSBYAGE", 1.10);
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

double HullBinderRater::rateSurchargeByRoute(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.SURCHARGEBYROUTE", 0.85);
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

double HullBinderRater::rateLoading(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.LOADING", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullBinderRater::rateDiscountByAge(const HullBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_BINDER.DISCOUNTBYAGE", 1.10);
    if (in.quantity > 1000000) {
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
