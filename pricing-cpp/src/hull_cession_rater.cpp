// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullCessionRater::HullCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull cession");
    }
}

double HullCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullCessionRater::baseRate(const HullCessionInput& in) const {
    const double rate = lookup("HULL_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> HullCessionRater::validate(const HullCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double HullCessionRater::rateLevyByRoute(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.LEVYBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCessionRater::rateLevyForPeril(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.LEVYFORPERIL", 1.00);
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

double HullCessionRater::rateBrokerageByRoute(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.BROKERAGEBYROUTE", 1.00);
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

double HullCessionRater::rateDiscountByClass(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCessionRater::rateBrokerageByClass(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.BROKERAGEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCessionRater::rateBrokerageForTerm(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.BROKERAGEFORTERM", 1.10);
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

double HullCessionRater::rateCommissionByAge(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.COMMISSIONBYAGE", 0.95);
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

double HullCessionRater::rateBrokerageForPeril(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.BROKERAGEFORPERIL", 1.10);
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

double HullCessionRater::rateSurchargeByClass(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.SURCHARGEBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCessionRater::rateDiscountForPeril(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.DISCOUNTFORPERIL", 1.00);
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

double HullCessionRater::rateReserveByAge(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.RESERVEBYAGE", 1.10);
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

double HullCessionRater::rateLoading(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.LOADING", 1.25);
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

double HullCessionRater::rateReserve(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.RESERVE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCessionRater::rateExcessByAge(const HullCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CESSION.EXCESSBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
