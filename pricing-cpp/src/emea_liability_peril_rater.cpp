// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityPerilRater::EmeaLiabilityPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability peril");
    }
}

double EmeaLiabilityPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityPerilRater::baseRate(const EmeaLiabilityPerilInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaLiabilityPerilRater::validate(const EmeaLiabilityPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaLiabilityPerilRater::rateSurchargeByAge(const EmeaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PERIL.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPerilRater::rateDiscount(const EmeaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PERIL.DISCOUNT", 0.95);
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

double EmeaLiabilityPerilRater::rateCommission(const EmeaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PERIL.COMMISSION", 1.00);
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

double EmeaLiabilityPerilRater::rateLevy(const EmeaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PERIL.LEVY", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPerilRater::rateReserveForTerm(const EmeaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PERIL.RESERVEFORTERM", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPerilRater::rateSurchargeByRoute(const EmeaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PERIL.SURCHARGEBYROUTE", 0.85);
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

double EmeaLiabilityPerilRater::rateReserve(const EmeaLiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PERIL.RESERVE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
