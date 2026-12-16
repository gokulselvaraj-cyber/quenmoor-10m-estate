// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreHoldRater::AmerOffshoreHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore hold");
    }
}

double AmerOffshoreHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreHoldRater::baseRate(const AmerOffshoreHoldInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerOffshoreHoldRater::validate(const AmerOffshoreHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerOffshoreHoldRater::rateExcessByRoute(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.EXCESSBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreHoldRater::rateLevyByClass(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.LEVYBYCLASS", 1.00);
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

double AmerOffshoreHoldRater::rateBrokerageByRoute(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.BROKERAGEBYROUTE", 1.00);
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

double AmerOffshoreHoldRater::rateCommissionByClass(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.COMMISSIONBYCLASS", 1.25);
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

double AmerOffshoreHoldRater::rateExcessForPeril(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreHoldRater::rateLevyForTerm(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.LEVYFORTERM", 0.85);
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

double AmerOffshoreHoldRater::rateExcessByAge(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.EXCESSBYAGE", 0.95);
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

double AmerOffshoreHoldRater::rateSurchargeByClass(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.SURCHARGEBYCLASS", 0.85);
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

double AmerOffshoreHoldRater::rateExcessByClass(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.EXCESSBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreHoldRater::rateLoadingForTerm(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.LOADINGFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreHoldRater::rateSurchargeForTerm(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.SURCHARGEFORTERM", 1.00);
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

double AmerOffshoreHoldRater::rateBrokerageForPeril(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.BROKERAGEFORPERIL", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreHoldRater::rateCommissionByRoute(const AmerOffshoreHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_HOLD.COMMISSIONBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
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
