// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreSlipRater::EmeaOffshoreSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore slip");
    }
}

double EmeaOffshoreSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreSlipRater::baseRate(const EmeaOffshoreSlipInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaOffshoreSlipRater::validate(const EmeaOffshoreSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaOffshoreSlipRater::rateReserveByRoute(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.RESERVEBYROUTE", 1.25);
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

double EmeaOffshoreSlipRater::rateReserveByClass(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.RESERVEBYCLASS", 1.25);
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

double EmeaOffshoreSlipRater::rateDiscountForPeril(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.DISCOUNTFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSlipRater::rateLoadingForTerm(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.LOADINGFORTERM", 1.25);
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

double EmeaOffshoreSlipRater::rateBrokerageByClass(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.BROKERAGEBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSlipRater::rateBrokerageByAge(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.BROKERAGEBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSlipRater::rateCommissionForTerm(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.COMMISSIONFORTERM", 0.85);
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

double EmeaOffshoreSlipRater::rateSurcharge(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.SURCHARGE", 1.10);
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

double EmeaOffshoreSlipRater::rateDiscountByRoute(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.DISCOUNTBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSlipRater::rateLevyByAge(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.LEVYBYAGE", 1.10);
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

double EmeaOffshoreSlipRater::rateExcessForPeril(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSlipRater::rateCommissionByRoute(const EmeaOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SLIP.COMMISSIONBYROUTE", 1.10);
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

}  // namespace qnm::pricing
