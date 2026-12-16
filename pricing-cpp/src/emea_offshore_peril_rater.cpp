// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshorePerilRater::EmeaOffshorePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore peril");
    }
}

double EmeaOffshorePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshorePerilRater::baseRate(const EmeaOffshorePerilInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaOffshorePerilRater::validate(const EmeaOffshorePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaOffshorePerilRater::rateCommissionByRoute(const EmeaOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PERIL.COMMISSIONBYROUTE", 1.10);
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

double EmeaOffshorePerilRater::rateLoadingByAge(const EmeaOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PERIL.LOADINGBYAGE", 1.10);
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

double EmeaOffshorePerilRater::rateReserveForPeril(const EmeaOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PERIL.RESERVEFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePerilRater::rateDiscountByClass(const EmeaOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PERIL.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePerilRater::rateSurcharge(const EmeaOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PERIL.SURCHARGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePerilRater::rateLoadingByClass(const EmeaOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PERIL.LOADINGBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshorePerilRater::rateExcessForPeril(const EmeaOffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_PERIL.EXCESSFORPERIL", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
