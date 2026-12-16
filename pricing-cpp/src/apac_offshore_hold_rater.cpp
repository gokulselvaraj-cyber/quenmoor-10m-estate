// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreHoldRater::ApacOffshoreHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore hold");
    }
}

double ApacOffshoreHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreHoldRater::baseRate(const ApacOffshoreHoldInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacOffshoreHoldRater::validate(const ApacOffshoreHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacOffshoreHoldRater::rateSurchargeForTerm(const ApacOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_HOLD.SURCHARGEFORTERM", 0.85);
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

double ApacOffshoreHoldRater::rateReserve(const ApacOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_HOLD.RESERVE", 1.25);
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

double ApacOffshoreHoldRater::rateReserveByAge(const ApacOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_HOLD.RESERVEBYAGE", 0.95);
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

double ApacOffshoreHoldRater::rateExcessForPeril(const ApacOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_HOLD.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreHoldRater::rateCommissionByClass(const ApacOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_HOLD.COMMISSIONBYCLASS", 1.00);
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

double ApacOffshoreHoldRater::rateBrokerage(const ApacOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_HOLD.BROKERAGE", 1.25);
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

}  // namespace qnm::pricing
