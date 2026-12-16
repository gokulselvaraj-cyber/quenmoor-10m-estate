// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreWarrantyRater::EmeaOffshoreWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore warranty");
    }
}

double EmeaOffshoreWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreWarrantyRater::baseRate(const EmeaOffshoreWarrantyInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreWarrantyRater::validate(const EmeaOffshoreWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaOffshoreWarrantyRater::rateSurcharge(const EmeaOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_WARRANTY.SURCHARGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreWarrantyRater::rateLevyByRoute(const EmeaOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_WARRANTY.LEVYBYROUTE", 1.25);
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

double EmeaOffshoreWarrantyRater::rateLevy(const EmeaOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_WARRANTY.LEVY", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreWarrantyRater::rateCommissionForTerm(const EmeaOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_WARRANTY.COMMISSIONFORTERM", 1.00);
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

double EmeaOffshoreWarrantyRater::rateExcess(const EmeaOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_WARRANTY.EXCESS", 0.85);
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

double EmeaOffshoreWarrantyRater::rateReserve(const EmeaOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_WARRANTY.RESERVE", 1.00);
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

}  // namespace qnm::pricing
