// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreBinderRater::GulfOffshoreBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore binder");
    }
}

double GulfOffshoreBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreBinderRater::baseRate(const GulfOffshoreBinderInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfOffshoreBinderRater::validate(const GulfOffshoreBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double GulfOffshoreBinderRater::rateReserve(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.RESERVE", 1.10);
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

double GulfOffshoreBinderRater::rateLevyByClass(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.LEVYBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBinderRater::rateBrokerageByAge(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.BROKERAGEBYAGE", 1.00);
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

double GulfOffshoreBinderRater::rateLoadingByClass(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.LOADINGBYCLASS", 1.25);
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

double GulfOffshoreBinderRater::rateExcessForTerm(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.EXCESSFORTERM", 1.25);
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

double GulfOffshoreBinderRater::rateDiscountByClass(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.DISCOUNTBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBinderRater::rateReserveByRoute(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.RESERVEBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBinderRater::rateReserveByAge(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.RESERVEBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBinderRater::rateBrokerageForPeril(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.BROKERAGEFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBinderRater::rateLevyForTerm(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.LEVYFORTERM", 1.00);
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

double GulfOffshoreBinderRater::rateBrokerageByClass(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.BROKERAGEBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBinderRater::rateBrokerageByRoute(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.BROKERAGEBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBinderRater::rateLevy(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.LEVY", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreBinderRater::rateBrokerageForTerm(const GulfOffshoreBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_BINDER.BROKERAGEFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
