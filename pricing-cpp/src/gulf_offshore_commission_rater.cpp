// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreCommissionRater::GulfOffshoreCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore commission");
    }
}

double GulfOffshoreCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreCommissionRater::baseRate(const GulfOffshoreCommissionInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfOffshoreCommissionRater::validate(const GulfOffshoreCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfOffshoreCommissionRater::rateDiscount(const GulfOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_COMMISSION.DISCOUNT", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCommissionRater::rateLevy(const GulfOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_COMMISSION.LEVY", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCommissionRater::rateReserveByClass(const GulfOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_COMMISSION.RESERVEBYCLASS", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCommissionRater::rateExcess(const GulfOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_COMMISSION.EXCESS", 1.00);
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

double GulfOffshoreCommissionRater::rateLoadingByAge(const GulfOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_COMMISSION.LOADINGBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCommissionRater::rateExcessForTerm(const GulfOffshoreCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_COMMISSION.EXCESSFORTERM", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
