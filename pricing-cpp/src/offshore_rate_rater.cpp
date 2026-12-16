// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreRateRater::OffshoreRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore rate");
    }
}

double OffshoreRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreRateRater::baseRate(const OffshoreRateInput& in) const {
    const double rate = lookup("OFFSHORE_RATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> OffshoreRateRater::validate(const OffshoreRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double OffshoreRateRater::rateDiscount(const OffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RATE.DISCOUNT", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRateRater::rateBrokerageForTerm(const OffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RATE.BROKERAGEFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRateRater::rateCommission(const OffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RATE.COMMISSION", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRateRater::rateExcessForPeril(const OffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RATE.EXCESSFORPERIL", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRateRater::rateReserveForTerm(const OffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RATE.RESERVEFORTERM", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreRateRater::rateSurchargeForTerm(const OffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RATE.SURCHARGEFORTERM", 1.00);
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

}  // namespace qnm::pricing
