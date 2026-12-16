// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityDeductibleRater::AmerLiabilityDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability deductible");
    }
}

double AmerLiabilityDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityDeductibleRater::baseRate(const AmerLiabilityDeductibleInput& in) const {
    const double rate = lookup("AMER_LIABILITY_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerLiabilityDeductibleRater::validate(const AmerLiabilityDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerLiabilityDeductibleRater::rateLoadingForPeril(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.LOADINGFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDeductibleRater::rateLoadingByClass(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.LOADINGBYCLASS", 0.85);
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

double AmerLiabilityDeductibleRater::rateCommissionByRoute(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.COMMISSIONBYROUTE", 0.85);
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

double AmerLiabilityDeductibleRater::rateDiscountByRoute(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.DISCOUNTBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDeductibleRater::rateReserveForPeril(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.RESERVEFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDeductibleRater::rateBrokerageByAge(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.BROKERAGEBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDeductibleRater::rateReserveByAge(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.RESERVEBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityDeductibleRater::rateLevy(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.LEVY", 1.00);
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

double AmerLiabilityDeductibleRater::rateCommissionForTerm(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.COMMISSIONFORTERM", 0.95);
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

double AmerLiabilityDeductibleRater::rateCommissionByClass(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.COMMISSIONBYCLASS", 0.95);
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

double AmerLiabilityDeductibleRater::rateLevyByRoute(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.LEVYBYROUTE", 1.25);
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

double AmerLiabilityDeductibleRater::rateSurcharge(const AmerLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_DEDUCTIBLE.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
