// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectTreatyRater::AmerProjectTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project treaty");
    }
}

double AmerProjectTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectTreatyRater::baseRate(const AmerProjectTreatyInput& in) const {
    const double rate = lookup("AMER_PROJECT_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerProjectTreatyRater::validate(const AmerProjectTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerProjectTreatyRater::rateLevy(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.LEVY", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTreatyRater::rateBrokerageByRoute(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.BROKERAGEBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTreatyRater::rateSurchargeByClass(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.SURCHARGEBYCLASS", 1.00);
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

double AmerProjectTreatyRater::rateReserveByRoute(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.RESERVEBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTreatyRater::rateSurchargeForPeril(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.SURCHARGEFORPERIL", 1.25);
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

double AmerProjectTreatyRater::rateCommissionByAge(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.COMMISSIONBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTreatyRater::rateLevyByRoute(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.LEVYBYROUTE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTreatyRater::rateExcessForTerm(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.EXCESSFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTreatyRater::rateCommissionForTerm(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.COMMISSIONFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTreatyRater::rateLoadingForPeril(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.LOADINGFORPERIL", 0.85);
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

double AmerProjectTreatyRater::rateExcessByClass(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.EXCESSBYCLASS", 0.85);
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

double AmerProjectTreatyRater::rateCommissionByClass(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.COMMISSIONBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectTreatyRater::rateDiscountByClass(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.DISCOUNTBYCLASS", 1.10);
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

double AmerProjectTreatyRater::rateExcessByAge(const AmerProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_TREATY.EXCESSBYAGE", 1.00);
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

}  // namespace qnm::pricing
