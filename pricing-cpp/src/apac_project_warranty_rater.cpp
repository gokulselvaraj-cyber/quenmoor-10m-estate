// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectWarrantyRater::ApacProjectWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project warranty");
    }
}

double ApacProjectWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectWarrantyRater::baseRate(const ApacProjectWarrantyInput& in) const {
    const double rate = lookup("APAC_PROJECT_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacProjectWarrantyRater::validate(const ApacProjectWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacProjectWarrantyRater::rateReserveForPeril(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.RESERVEFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectWarrantyRater::rateSurchargeForPeril(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.SURCHARGEFORPERIL", 1.10);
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

double ApacProjectWarrantyRater::rateCommission(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.COMMISSION", 1.25);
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

double ApacProjectWarrantyRater::rateBrokerageForTerm(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.BROKERAGEFORTERM", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectWarrantyRater::rateLoading(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.LOADING", 0.85);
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

double ApacProjectWarrantyRater::rateBrokerageForPeril(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.BROKERAGEFORPERIL", 1.10);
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

double ApacProjectWarrantyRater::rateDiscount(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.DISCOUNT", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectWarrantyRater::rateLevy(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.LEVY", 0.85);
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

double ApacProjectWarrantyRater::rateDiscountByAge(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.DISCOUNTBYAGE", 1.25);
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

double ApacProjectWarrantyRater::rateCommissionForTerm(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.COMMISSIONFORTERM", 1.10);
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

double ApacProjectWarrantyRater::rateLoadingForPeril(const ApacProjectWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_WARRANTY.LOADINGFORPERIL", 1.10);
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

}  // namespace qnm::pricing
