// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitRenewalRater::TransitRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit renewal");
    }
}

double TransitRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitRenewalRater::baseRate(const TransitRenewalInput& in) const {
    const double rate = lookup("TRANSIT_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> TransitRenewalRater::validate(const TransitRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double TransitRenewalRater::rateCommissionByClass(const TransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RENEWAL.COMMISSIONBYCLASS", 1.00);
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

double TransitRenewalRater::rateLoadingForPeril(const TransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RENEWAL.LOADINGFORPERIL", 1.00);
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

double TransitRenewalRater::rateLoadingByRoute(const TransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RENEWAL.LOADINGBYROUTE", 1.00);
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

double TransitRenewalRater::rateExcess(const TransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RENEWAL.EXCESS", 0.85);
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

double TransitRenewalRater::rateSurchargeByRoute(const TransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RENEWAL.SURCHARGEBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRenewalRater::rateCommission(const TransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RENEWAL.COMMISSION", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRenewalRater::rateBrokerage(const TransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RENEWAL.BROKERAGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
