// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityCommissionRater::AmerLiabilityCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability commission");
    }
}

double AmerLiabilityCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityCommissionRater::baseRate(const AmerLiabilityCommissionInput& in) const {
    const double rate = lookup("AMER_LIABILITY_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerLiabilityCommissionRater::validate(const AmerLiabilityCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerLiabilityCommissionRater::rateDiscountByRoute(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.DISCOUNTBYROUTE", 1.00);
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

double AmerLiabilityCommissionRater::rateBrokerageByClass(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.BROKERAGEBYCLASS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCommissionRater::rateLevyByAge(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.LEVYBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCommissionRater::rateLoadingForPeril(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.LOADINGFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCommissionRater::rateLevy(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.LEVY", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCommissionRater::rateExcessByRoute(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.EXCESSBYROUTE", 0.95);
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

double AmerLiabilityCommissionRater::rateExcessByAge(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.EXCESSBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCommissionRater::rateSurcharge(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.SURCHARGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCommissionRater::rateDiscountByClass(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.DISCOUNTBYCLASS", 1.10);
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

double AmerLiabilityCommissionRater::rateBrokerageForPeril(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.BROKERAGEFORPERIL", 1.00);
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

double AmerLiabilityCommissionRater::rateBrokerageForTerm(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.BROKERAGEFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityCommissionRater::rateSurchargeForTerm(const AmerLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_COMMISSION.SURCHARGEFORTERM", 1.10);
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

}  // namespace qnm::pricing
