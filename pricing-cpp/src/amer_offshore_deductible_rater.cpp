// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreDeductibleRater::AmerOffshoreDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore deductible");
    }
}

double AmerOffshoreDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreDeductibleRater::baseRate(const AmerOffshoreDeductibleInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerOffshoreDeductibleRater::validate(const AmerOffshoreDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerOffshoreDeductibleRater::rateSurchargeByClass(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.SURCHARGEBYCLASS", 0.95);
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

double AmerOffshoreDeductibleRater::rateLevy(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.LEVY", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDeductibleRater::rateSurchargeForTerm(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.SURCHARGEFORTERM", 0.95);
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

double AmerOffshoreDeductibleRater::rateDiscount(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.DISCOUNT", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDeductibleRater::rateBrokerage(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.BROKERAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDeductibleRater::rateReserveForTerm(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.RESERVEFORTERM", 0.85);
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

double AmerOffshoreDeductibleRater::rateCommission(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.COMMISSION", 0.95);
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

double AmerOffshoreDeductibleRater::rateReserveForPeril(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.RESERVEFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDeductibleRater::rateDiscountForPeril(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.DISCOUNTFORPERIL", 1.00);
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

double AmerOffshoreDeductibleRater::rateCommissionForPeril(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.COMMISSIONFORPERIL", 0.95);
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

double AmerOffshoreDeductibleRater::rateLevyByAge(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.LEVYBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDeductibleRater::rateExcessForTerm(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.EXCESSFORTERM", 0.95);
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

double AmerOffshoreDeductibleRater::rateLoading(const AmerOffshoreDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DEDUCTIBLE.LOADING", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
