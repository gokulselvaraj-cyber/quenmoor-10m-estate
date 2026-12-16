// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoTreatyRater::ApacCargoTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo treaty");
    }
}

double ApacCargoTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoTreatyRater::baseRate(const ApacCargoTreatyInput& in) const {
    const double rate = lookup("APAC_CARGO_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacCargoTreatyRater::validate(const ApacCargoTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacCargoTreatyRater::rateDiscountByRoute(const ApacCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TREATY.DISCOUNTBYROUTE", 0.85);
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

double ApacCargoTreatyRater::rateBrokerageForTerm(const ApacCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TREATY.BROKERAGEFORTERM", 1.10);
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

double ApacCargoTreatyRater::rateDiscountForTerm(const ApacCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TREATY.DISCOUNTFORTERM", 1.25);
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

double ApacCargoTreatyRater::rateCommissionByAge(const ApacCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TREATY.COMMISSIONBYAGE", 0.95);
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

double ApacCargoTreatyRater::rateLevyByClass(const ApacCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TREATY.LEVYBYCLASS", 0.95);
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

double ApacCargoTreatyRater::rateSurcharge(const ApacCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TREATY.SURCHARGE", 0.85);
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

double ApacCargoTreatyRater::rateCommissionForPeril(const ApacCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TREATY.COMMISSIONFORPERIL", 1.25);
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

double ApacCargoTreatyRater::rateLevyForPeril(const ApacCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TREATY.LEVYFORPERIL", 1.10);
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

double ApacCargoTreatyRater::rateBrokerage(const ApacCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_TREATY.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
