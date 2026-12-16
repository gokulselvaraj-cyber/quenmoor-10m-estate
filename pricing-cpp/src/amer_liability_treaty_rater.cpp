// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityTreatyRater::AmerLiabilityTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability treaty");
    }
}

double AmerLiabilityTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityTreatyRater::baseRate(const AmerLiabilityTreatyInput& in) const {
    const double rate = lookup("AMER_LIABILITY_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerLiabilityTreatyRater::validate(const AmerLiabilityTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double AmerLiabilityTreatyRater::rateSurchargeForTerm(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.SURCHARGEFORTERM", 1.10);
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

double AmerLiabilityTreatyRater::rateBrokerage(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.BROKERAGE", 1.25);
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

double AmerLiabilityTreatyRater::rateCommission(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.COMMISSION", 1.10);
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

double AmerLiabilityTreatyRater::rateLoadingByAge(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.LOADINGBYAGE", 0.85);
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

double AmerLiabilityTreatyRater::rateBrokerageByClass(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.BROKERAGEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityTreatyRater::rateReserveByRoute(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.RESERVEBYROUTE", 1.10);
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

double AmerLiabilityTreatyRater::rateReserveForTerm(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.RESERVEFORTERM", 1.25);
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

double AmerLiabilityTreatyRater::rateBrokerageByAge(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.BROKERAGEBYAGE", 1.00);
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

double AmerLiabilityTreatyRater::rateDiscount(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.DISCOUNT", 1.25);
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

double AmerLiabilityTreatyRater::rateDiscountByRoute(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.DISCOUNTBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityTreatyRater::rateBrokerageByRoute(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.BROKERAGEBYROUTE", 1.10);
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

double AmerLiabilityTreatyRater::rateLoadingForTerm(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.LOADINGFORTERM", 1.10);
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

double AmerLiabilityTreatyRater::rateExcessByRoute(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.EXCESSBYROUTE", 1.10);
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

double AmerLiabilityTreatyRater::rateBrokerageForPeril(const AmerLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_TREATY.BROKERAGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
