// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullCertificateRater::AmerHullCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull certificate");
    }
}

double AmerHullCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullCertificateRater::baseRate(const AmerHullCertificateInput& in) const {
    const double rate = lookup("AMER_HULL_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerHullCertificateRater::validate(const AmerHullCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerHullCertificateRater::rateDiscountByAge(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.DISCOUNTBYAGE", 1.10);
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

double AmerHullCertificateRater::rateCommissionForPeril(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.COMMISSIONFORPERIL", 1.00);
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

double AmerHullCertificateRater::rateReserve(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.RESERVE", 0.85);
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

double AmerHullCertificateRater::rateLevyForTerm(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.LEVYFORTERM", 0.85);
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

double AmerHullCertificateRater::rateLevyByAge(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.LEVYBYAGE", 1.00);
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

double AmerHullCertificateRater::rateDiscount(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.DISCOUNT", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCertificateRater::rateReserveForPeril(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.RESERVEFORPERIL", 1.25);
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

double AmerHullCertificateRater::rateLoading(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.LOADING", 1.10);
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

double AmerHullCertificateRater::rateBrokerageByRoute(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.BROKERAGEBYROUTE", 1.25);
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

double AmerHullCertificateRater::rateLoadingByRoute(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.LOADINGBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCertificateRater::rateBrokerageForTerm(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.BROKERAGEFORTERM", 1.00);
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

double AmerHullCertificateRater::rateSurchargeByClass(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullCertificateRater::rateCommissionByClass(const AmerHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_CERTIFICATE.COMMISSIONBYCLASS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
