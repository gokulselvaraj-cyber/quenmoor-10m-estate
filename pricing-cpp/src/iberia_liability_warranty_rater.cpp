// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityWarrantyRater::IberiaLiabilityWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability warranty");
    }
}

double IberiaLiabilityWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityWarrantyRater::baseRate(const IberiaLiabilityWarrantyInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaLiabilityWarrantyRater::validate(const IberiaLiabilityWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaLiabilityWarrantyRater::rateCommissionByRoute(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.COMMISSIONBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityWarrantyRater::rateLevyByClass(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.LEVYBYCLASS", 0.95);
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

double IberiaLiabilityWarrantyRater::rateReserve(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.RESERVE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityWarrantyRater::rateLoading(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.LOADING", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityWarrantyRater::rateDiscountForTerm(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.DISCOUNTFORTERM", 1.25);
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

double IberiaLiabilityWarrantyRater::rateCommission(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.COMMISSION", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityWarrantyRater::rateSurchargeByClass(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.SURCHARGEBYCLASS", 0.85);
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

double IberiaLiabilityWarrantyRater::rateExcessForTerm(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.EXCESSFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityWarrantyRater::rateBrokerageByClass(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.BROKERAGEBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityWarrantyRater::rateLevy(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.LEVY", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityWarrantyRater::rateLoadingByAge(const IberiaLiabilityWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_WARRANTY.LOADINGBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
