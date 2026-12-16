// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreReserveRater::EmeaOffshoreReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore reserve");
    }
}

double EmeaOffshoreReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreReserveRater::baseRate(const EmeaOffshoreReserveInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreReserveRater::validate(const EmeaOffshoreReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaOffshoreReserveRater::rateSurchargeForPeril(const EmeaOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RESERVE.SURCHARGEFORPERIL", 1.10);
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

double EmeaOffshoreReserveRater::rateBrokerageByClass(const EmeaOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RESERVE.BROKERAGEBYCLASS", 1.00);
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

double EmeaOffshoreReserveRater::rateCommissionByAge(const EmeaOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RESERVE.COMMISSIONBYAGE", 0.95);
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

double EmeaOffshoreReserveRater::rateBrokerageByRoute(const EmeaOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RESERVE.BROKERAGEBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReserveRater::rateCommission(const EmeaOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RESERVE.COMMISSION", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreReserveRater::rateCommissionByClass(const EmeaOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RESERVE.COMMISSIONBYCLASS", 0.95);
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

}  // namespace qnm::pricing
