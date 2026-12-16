// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceReserveRater::GulfReinsuranceReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance reserve");
    }
}

double GulfReinsuranceReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceReserveRater::baseRate(const GulfReinsuranceReserveInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceReserveRater::validate(const GulfReinsuranceReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfReinsuranceReserveRater::rateSurcharge(const GulfReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RESERVE.SURCHARGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceReserveRater::rateLoadingByRoute(const GulfReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RESERVE.LOADINGBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceReserveRater::rateLoading(const GulfReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RESERVE.LOADING", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceReserveRater::rateExcessByAge(const GulfReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RESERVE.EXCESSBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceReserveRater::rateDiscountForPeril(const GulfReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RESERVE.DISCOUNTFORPERIL", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceReserveRater::rateCommission(const GulfReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RESERVE.COMMISSION", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceReserveRater::rateLoadingByClass(const GulfReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RESERVE.LOADINGBYCLASS", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceReserveRater::rateSurchargeByRoute(const GulfReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RESERVE.SURCHARGEBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceReserveRater::rateReserveByClass(const GulfReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_RESERVE.RESERVEBYCLASS", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
