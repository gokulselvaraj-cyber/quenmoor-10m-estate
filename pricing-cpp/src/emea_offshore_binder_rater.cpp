// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreBinderRater::EmeaOffshoreBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore binder");
    }
}

double EmeaOffshoreBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreBinderRater::baseRate(const EmeaOffshoreBinderInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreBinderRater::validate(const EmeaOffshoreBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaOffshoreBinderRater::rateSurcharge(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.SURCHARGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBinderRater::rateLevyForTerm(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.LEVYFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBinderRater::rateCommissionByAge(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.COMMISSIONBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBinderRater::rateLevyByAge(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.LEVYBYAGE", 1.10);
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

double EmeaOffshoreBinderRater::rateCommissionForPeril(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.COMMISSIONFORPERIL", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBinderRater::rateDiscountByAge(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.DISCOUNTBYAGE", 0.85);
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

double EmeaOffshoreBinderRater::rateSurchargeByRoute(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.SURCHARGEBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBinderRater::rateLoadingByAge(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.LOADINGBYAGE", 1.00);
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

double EmeaOffshoreBinderRater::rateDiscountByRoute(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.DISCOUNTBYROUTE", 1.00);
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

double EmeaOffshoreBinderRater::rateLevyByClass(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.LEVYBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBinderRater::rateReserveForTerm(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.RESERVEFORTERM", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBinderRater::rateExcessByClass(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.EXCESSBYCLASS", 1.25);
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

double EmeaOffshoreBinderRater::rateSurchargeForTerm(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.SURCHARGEFORTERM", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBinderRater::rateCommissionForTerm(const EmeaOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BINDER.COMMISSIONFORTERM", 0.85);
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

}  // namespace qnm::pricing
