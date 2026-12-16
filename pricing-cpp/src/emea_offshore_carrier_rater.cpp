// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreCarrierRater::EmeaOffshoreCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore carrier");
    }
}

double EmeaOffshoreCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreCarrierRater::baseRate(const EmeaOffshoreCarrierInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaOffshoreCarrierRater::validate(const EmeaOffshoreCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaOffshoreCarrierRater::rateDiscount(const EmeaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CARRIER.DISCOUNT", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCarrierRater::rateLoadingForPeril(const EmeaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CARRIER.LOADINGFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCarrierRater::rateLoadingByClass(const EmeaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CARRIER.LOADINGBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCarrierRater::rateReserveByRoute(const EmeaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CARRIER.RESERVEBYROUTE", 1.00);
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

double EmeaOffshoreCarrierRater::rateDiscountByRoute(const EmeaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CARRIER.DISCOUNTBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCarrierRater::rateCommissionByClass(const EmeaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CARRIER.COMMISSIONBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCarrierRater::rateLoadingForTerm(const EmeaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CARRIER.LOADINGFORTERM", 0.95);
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

double EmeaOffshoreCarrierRater::rateExcessByClass(const EmeaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CARRIER.EXCESSBYCLASS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCarrierRater::rateReserveForTerm(const EmeaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CARRIER.RESERVEFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCarrierRater::rateLevyByRoute(const EmeaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CARRIER.LEVYBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
