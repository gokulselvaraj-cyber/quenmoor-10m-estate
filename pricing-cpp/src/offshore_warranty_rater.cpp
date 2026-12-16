// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreWarrantyRater::OffshoreWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore warranty");
    }
}

double OffshoreWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreWarrantyRater::baseRate(const OffshoreWarrantyInput& in) const {
    const double rate = lookup("OFFSHORE_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> OffshoreWarrantyRater::validate(const OffshoreWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double OffshoreWarrantyRater::rateLevyByClass(const OffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_WARRANTY.LEVYBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreWarrantyRater::rateCommissionByClass(const OffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_WARRANTY.COMMISSIONBYCLASS", 1.25);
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

double OffshoreWarrantyRater::rateDiscountForTerm(const OffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_WARRANTY.DISCOUNTFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreWarrantyRater::rateLoading(const OffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_WARRANTY.LOADING", 0.85);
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

double OffshoreWarrantyRater::rateCommission(const OffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_WARRANTY.COMMISSION", 1.25);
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

double OffshoreWarrantyRater::rateCommissionForPeril(const OffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_WARRANTY.COMMISSIONFORPERIL", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
