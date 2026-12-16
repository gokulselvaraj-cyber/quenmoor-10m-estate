// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceHoldRater::ApacReinsuranceHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance hold");
    }
}

double ApacReinsuranceHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceHoldRater::baseRate(const ApacReinsuranceHoldInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacReinsuranceHoldRater::validate(const ApacReinsuranceHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacReinsuranceHoldRater::rateExcessByRoute(const ApacReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_HOLD.EXCESSBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceHoldRater::rateSurchargeByAge(const ApacReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_HOLD.SURCHARGEBYAGE", 1.10);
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

double ApacReinsuranceHoldRater::rateDiscountForPeril(const ApacReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_HOLD.DISCOUNTFORPERIL", 1.10);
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

double ApacReinsuranceHoldRater::rateCommissionByClass(const ApacReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_HOLD.COMMISSIONBYCLASS", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceHoldRater::rateSurchargeByRoute(const ApacReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_HOLD.SURCHARGEBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceHoldRater::rateDiscountForTerm(const ApacReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_HOLD.DISCOUNTFORTERM", 1.25);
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

double ApacReinsuranceHoldRater::rateReserveForPeril(const ApacReinsuranceHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_HOLD.RESERVEFORPERIL", 0.95);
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
