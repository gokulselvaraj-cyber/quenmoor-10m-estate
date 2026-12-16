// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreWarrantyRater::ApacOffshoreWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore warranty");
    }
}

double ApacOffshoreWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreWarrantyRater::baseRate(const ApacOffshoreWarrantyInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacOffshoreWarrantyRater::validate(const ApacOffshoreWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacOffshoreWarrantyRater::rateDiscount(const ApacOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_WARRANTY.DISCOUNT", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreWarrantyRater::rateLoadingByClass(const ApacOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_WARRANTY.LOADINGBYCLASS", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreWarrantyRater::rateSurchargeByRoute(const ApacOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_WARRANTY.SURCHARGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreWarrantyRater::rateSurchargeForTerm(const ApacOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_WARRANTY.SURCHARGEFORTERM", 1.25);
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

double ApacOffshoreWarrantyRater::rateSurchargeByAge(const ApacOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_WARRANTY.SURCHARGEBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreWarrantyRater::rateLoadingForTerm(const ApacOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_WARRANTY.LOADINGFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
