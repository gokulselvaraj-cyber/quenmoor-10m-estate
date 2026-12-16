// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreTreatyRater::AmerOffshoreTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore treaty");
    }
}

double AmerOffshoreTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreTreatyRater::baseRate(const AmerOffshoreTreatyInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerOffshoreTreatyRater::validate(const AmerOffshoreTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double AmerOffshoreTreatyRater::rateBrokerageByClass(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.BROKERAGEBYCLASS", 0.95);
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

double AmerOffshoreTreatyRater::rateLevyByRoute(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.LEVYBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreTreatyRater::rateDiscountByRoute(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.DISCOUNTBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreTreatyRater::rateLoadingForPeril(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.LOADINGFORPERIL", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreTreatyRater::rateCommission(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.COMMISSION", 0.95);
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

double AmerOffshoreTreatyRater::rateCommissionForPeril(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.COMMISSIONFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreTreatyRater::rateExcess(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.EXCESS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreTreatyRater::rateExcessByAge(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.EXCESSBYAGE", 0.85);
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

double AmerOffshoreTreatyRater::rateLoading(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.LOADING", 1.00);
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

double AmerOffshoreTreatyRater::rateSurcharge(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.SURCHARGE", 0.85);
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

double AmerOffshoreTreatyRater::rateLoadingForTerm(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.LOADINGFORTERM", 1.25);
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

double AmerOffshoreTreatyRater::rateSurchargeByClass(const AmerOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_TREATY.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
