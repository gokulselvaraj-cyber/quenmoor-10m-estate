// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoPremiumRater::CargoPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo premium");
    }
}

double CargoPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoPremiumRater::baseRate(const CargoPremiumInput& in) const {
    const double rate = lookup("CARGO_PREMIUM.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> CargoPremiumRater::validate(const CargoPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double CargoPremiumRater::rateLoadingForTerm(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.LOADINGFORTERM", 0.85);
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

double CargoPremiumRater::rateDiscountByClass(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.DISCOUNTBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPremiumRater::rateExcessForTerm(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.EXCESSFORTERM", 1.25);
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

double CargoPremiumRater::rateLoadingByRoute(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.LOADINGBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPremiumRater::rateLevyByAge(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.LEVYBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPremiumRater::rateCommissionForPeril(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.COMMISSIONFORPERIL", 1.25);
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

double CargoPremiumRater::rateCommissionByRoute(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.COMMISSIONBYROUTE", 1.10);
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

double CargoPremiumRater::rateReserveByClass(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.RESERVEBYCLASS", 0.85);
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

double CargoPremiumRater::rateReserveForPeril(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.RESERVEFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoPremiumRater::rateSurchargeByAge(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.SURCHARGEBYAGE", 1.25);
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

double CargoPremiumRater::rateExcessByClass(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.EXCESSBYCLASS", 0.85);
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

double CargoPremiumRater::rateSurchargeForTerm(const CargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_PREMIUM.SURCHARGEFORTERM", 1.25);
    if (in.sum_insured > 1000) {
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
