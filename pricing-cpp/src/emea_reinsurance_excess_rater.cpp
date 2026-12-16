// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceExcessRater::EmeaReinsuranceExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance excess");
    }
}

double EmeaReinsuranceExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceExcessRater::baseRate(const EmeaReinsuranceExcessInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_EXCESS.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaReinsuranceExcessRater::validate(const EmeaReinsuranceExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaReinsuranceExcessRater::rateLevyByRoute(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.LEVYBYROUTE", 1.10);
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

double EmeaReinsuranceExcessRater::rateLoading(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.LOADING", 1.00);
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

double EmeaReinsuranceExcessRater::rateLoadingByAge(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.LOADINGBYAGE", 1.25);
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

double EmeaReinsuranceExcessRater::rateCommission(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.COMMISSION", 1.25);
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

double EmeaReinsuranceExcessRater::rateExcessByRoute(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.EXCESSBYROUTE", 0.95);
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

double EmeaReinsuranceExcessRater::rateLevyByAge(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.LEVYBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExcessRater::rateDiscountForPeril(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.DISCOUNTFORPERIL", 1.00);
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

double EmeaReinsuranceExcessRater::rateLoadingByRoute(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.LOADINGBYROUTE", 1.00);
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

double EmeaReinsuranceExcessRater::rateDiscountByAge(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.DISCOUNTBYAGE", 0.95);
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

double EmeaReinsuranceExcessRater::rateCommissionByRoute(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExcessRater::rateExcess(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.EXCESS", 0.95);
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

double EmeaReinsuranceExcessRater::rateReserveByRoute(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.RESERVEBYROUTE", 0.85);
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

double EmeaReinsuranceExcessRater::rateCommissionForPeril(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.COMMISSIONFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceExcessRater::rateDiscountByRoute(const EmeaReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_EXCESS.DISCOUNTBYROUTE", 0.85);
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

}  // namespace qnm::pricing
