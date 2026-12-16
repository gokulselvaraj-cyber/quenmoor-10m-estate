// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityCessionRater::AmerLiabilityCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability cession");
    }
}

double AmerLiabilityCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityCessionRater::baseRate(const AmerLiabilityCessionInput& in) const {
    const double rate = lookup("AMER_LIABILITY_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerLiabilityCessionRater::validate(const AmerLiabilityCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerLiabilityCessionRater::rateCommissionByAge(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.COMMISSIONBYAGE", 1.25);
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

double AmerLiabilityCessionRater::rateDiscount(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.DISCOUNT", 1.10);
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

double AmerLiabilityCessionRater::rateSurchargeByAge(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.SURCHARGEBYAGE", 0.85);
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

double AmerLiabilityCessionRater::rateExcessForPeril(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.EXCESSFORPERIL", 1.00);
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

double AmerLiabilityCessionRater::rateSurchargeForTerm(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.SURCHARGEFORTERM", 1.00);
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

double AmerLiabilityCessionRater::rateReserveByRoute(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.RESERVEBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCessionRater::rateCommissionByRoute(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.COMMISSIONBYROUTE", 0.95);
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

double AmerLiabilityCessionRater::rateLoadingForPeril(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.LOADINGFORPERIL", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCessionRater::rateLevyByClass(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.LEVYBYCLASS", 0.95);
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

double AmerLiabilityCessionRater::rateExcessForTerm(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.EXCESSFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCessionRater::rateBrokerageByClass(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.BROKERAGEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCessionRater::rateDiscountByClass(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.DISCOUNTBYCLASS", 0.85);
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

double AmerLiabilityCessionRater::rateDiscountForTerm(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.DISCOUNTFORTERM", 1.10);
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

double AmerLiabilityCessionRater::rateLevyByRoute(const AmerLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_CESSION.LEVYBYROUTE", 1.10);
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

}  // namespace qnm::pricing
