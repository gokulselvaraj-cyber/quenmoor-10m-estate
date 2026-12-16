// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityHoldRater::ApacLiabilityHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability hold");
    }
}

double ApacLiabilityHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityHoldRater::baseRate(const ApacLiabilityHoldInput& in) const {
    const double rate = lookup("APAC_LIABILITY_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacLiabilityHoldRater::validate(const ApacLiabilityHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacLiabilityHoldRater::rateBrokerageForPeril(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.BROKERAGEFORPERIL", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityHoldRater::rateLoadingForTerm(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.LOADINGFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityHoldRater::rateLevyByAge(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.LEVYBYAGE", 0.95);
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

double ApacLiabilityHoldRater::rateLoadingByRoute(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.LOADINGBYROUTE", 1.00);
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

double ApacLiabilityHoldRater::rateCommissionForTerm(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.COMMISSIONFORTERM", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityHoldRater::rateExcessByRoute(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.EXCESSBYROUTE", 0.95);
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

double ApacLiabilityHoldRater::rateDiscountForPeril(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.DISCOUNTFORPERIL", 0.85);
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

double ApacLiabilityHoldRater::rateSurchargeForPeril(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.SURCHARGEFORPERIL", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityHoldRater::rateReserveByAge(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.RESERVEBYAGE", 0.85);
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

double ApacLiabilityHoldRater::rateExcessByAge(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.EXCESSBYAGE", 1.00);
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

double ApacLiabilityHoldRater::rateExcessByClass(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.EXCESSBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityHoldRater::rateExcessForTerm(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.EXCESSFORTERM", 1.00);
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

double ApacLiabilityHoldRater::rateDiscountForTerm(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.DISCOUNTFORTERM", 1.10);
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

double ApacLiabilityHoldRater::rateReserve(const ApacLiabilityHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_HOLD.RESERVE", 0.85);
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

}  // namespace qnm::pricing
