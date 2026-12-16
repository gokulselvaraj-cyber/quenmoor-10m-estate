// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreExcessRater::ApacOffshoreExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore excess");
    }
}

double ApacOffshoreExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreExcessRater::baseRate(const ApacOffshoreExcessInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacOffshoreExcessRater::validate(const ApacOffshoreExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacOffshoreExcessRater::rateReserveForTerm(const ApacOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCESS.RESERVEFORTERM", 0.95);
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

double ApacOffshoreExcessRater::rateDiscountForTerm(const ApacOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCESS.DISCOUNTFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExcessRater::rateDiscountForPeril(const ApacOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCESS.DISCOUNTFORPERIL", 0.95);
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

double ApacOffshoreExcessRater::rateBrokerageByRoute(const ApacOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCESS.BROKERAGEBYROUTE", 0.85);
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

double ApacOffshoreExcessRater::rateCommissionByAge(const ApacOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCESS.COMMISSIONBYAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExcessRater::rateDiscount(const ApacOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCESS.DISCOUNT", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExcessRater::rateReserveByRoute(const ApacOffshoreExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXCESS.RESERVEBYROUTE", 1.10);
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
