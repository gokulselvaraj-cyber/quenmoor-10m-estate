// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullCarrierRater::HullCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull carrier");
    }
}

double HullCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullCarrierRater::baseRate(const HullCarrierInput& in) const {
    const double rate = lookup("HULL_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> HullCarrierRater::validate(const HullCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double HullCarrierRater::rateLevyByAge(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.LEVYBYAGE", 0.85);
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

double HullCarrierRater::rateSurchargeByAge(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.SURCHARGEBYAGE", 1.10);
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

double HullCarrierRater::rateLoading(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.LOADING", 0.85);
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

double HullCarrierRater::rateCommissionByAge(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.COMMISSIONBYAGE", 0.95);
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

double HullCarrierRater::rateSurcharge(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.SURCHARGE", 1.10);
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

double HullCarrierRater::rateCommissionByRoute(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.COMMISSIONBYROUTE", 0.95);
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

double HullCarrierRater::rateBrokerage(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.BROKERAGE", 0.85);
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

double HullCarrierRater::rateDiscountForTerm(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.DISCOUNTFORTERM", 1.10);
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

double HullCarrierRater::rateLevyForPeril(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.LEVYFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCarrierRater::rateCommission(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.COMMISSION", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCarrierRater::rateBrokerageByRoute(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.BROKERAGEBYROUTE", 1.10);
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

double HullCarrierRater::rateCommissionForPeril(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.COMMISSIONFORPERIL", 1.25);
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

double HullCarrierRater::rateReserveByClass(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.RESERVEBYCLASS", 1.00);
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

double HullCarrierRater::rateLevy(const HullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CARRIER.LEVY", 1.10);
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

}  // namespace qnm::pricing
