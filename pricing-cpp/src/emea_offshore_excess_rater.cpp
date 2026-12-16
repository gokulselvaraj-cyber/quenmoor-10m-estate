// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreExcessRater::EmeaOffshoreExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore excess");
    }
}

double EmeaOffshoreExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreExcessRater::baseRate(const EmeaOffshoreExcessInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_EXCESS.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreExcessRater::validate(const EmeaOffshoreExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaOffshoreExcessRater::rateDiscountByRoute(const EmeaOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_EXCESS.DISCOUNTBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreExcessRater::rateSurchargeByClass(const EmeaOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_EXCESS.SURCHARGEBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreExcessRater::rateLoading(const EmeaOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_EXCESS.LOADING", 0.95);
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

double EmeaOffshoreExcessRater::rateCommissionForTerm(const EmeaOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_EXCESS.COMMISSIONFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreExcessRater::rateSurchargeByRoute(const EmeaOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_EXCESS.SURCHARGEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
