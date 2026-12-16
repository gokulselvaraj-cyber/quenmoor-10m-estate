// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandCancellationRater::GulfInlandCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland cancellation");
    }
}

double GulfInlandCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandCancellationRater::baseRate(const GulfInlandCancellationInput& in) const {
    const double rate = lookup("GULF_INLAND_CANCELLATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfInlandCancellationRater::validate(const GulfInlandCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double GulfInlandCancellationRater::rateLoadingForPeril(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.LOADINGFORPERIL", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandCancellationRater::rateLevyByClass(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.LEVYBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandCancellationRater::rateExcess(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.EXCESS", 0.85);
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

double GulfInlandCancellationRater::rateReserveForPeril(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.RESERVEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandCancellationRater::rateDiscountByClass(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.DISCOUNTBYCLASS", 1.00);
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

double GulfInlandCancellationRater::rateExcessByAge(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.EXCESSBYAGE", 1.00);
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

double GulfInlandCancellationRater::rateDiscountByAge(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.DISCOUNTBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandCancellationRater::rateReserveByRoute(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.RESERVEBYROUTE", 1.10);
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

double GulfInlandCancellationRater::rateBrokerageForPeril(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.BROKERAGEFORPERIL", 1.10);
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

double GulfInlandCancellationRater::rateCommissionForPeril(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.COMMISSIONFORPERIL", 0.95);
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

double GulfInlandCancellationRater::rateSurchargeByAge(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.SURCHARGEBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandCancellationRater::rateBrokerageForTerm(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.BROKERAGEFORTERM", 1.10);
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

double GulfInlandCancellationRater::rateExcessForPeril(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandCancellationRater::rateBrokerageByRoute(const GulfInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_CANCELLATION.BROKERAGEBYROUTE", 0.95);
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
