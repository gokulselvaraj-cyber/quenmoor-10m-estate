// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsurancePerilRater::GulfReinsurancePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance peril");
    }
}

double GulfReinsurancePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsurancePerilRater::baseRate(const GulfReinsurancePerilInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfReinsurancePerilRater::validate(const GulfReinsurancePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double GulfReinsurancePerilRater::rateLoadingByAge(const GulfReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PERIL.LOADINGBYAGE", 1.25);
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

double GulfReinsurancePerilRater::rateSurchargeForPeril(const GulfReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PERIL.SURCHARGEFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePerilRater::rateDiscountByAge(const GulfReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PERIL.DISCOUNTBYAGE", 0.95);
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

double GulfReinsurancePerilRater::rateLevyByRoute(const GulfReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PERIL.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePerilRater::rateSurchargeByClass(const GulfReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PERIL.SURCHARGEBYCLASS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePerilRater::rateLevyByAge(const GulfReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PERIL.LEVYBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePerilRater::rateCommissionByRoute(const GulfReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PERIL.COMMISSIONBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsurancePerilRater::rateCommissionByClass(const GulfReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_PERIL.COMMISSIONBYCLASS", 1.25);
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

}  // namespace qnm::pricing
