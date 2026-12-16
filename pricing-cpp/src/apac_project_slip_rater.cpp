// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectSlipRater::ApacProjectSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project slip");
    }
}

double ApacProjectSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectSlipRater::baseRate(const ApacProjectSlipInput& in) const {
    const double rate = lookup("APAC_PROJECT_SLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacProjectSlipRater::validate(const ApacProjectSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacProjectSlipRater::rateBrokerageForPeril(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.BROKERAGEFORPERIL", 0.85);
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

double ApacProjectSlipRater::rateBrokerage(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.BROKERAGE", 0.85);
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

double ApacProjectSlipRater::rateReserveByClass(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.RESERVEBYCLASS", 1.25);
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

double ApacProjectSlipRater::rateDiscountForPeril(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.DISCOUNTFORPERIL", 0.95);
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

double ApacProjectSlipRater::rateLevyForPeril(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.LEVYFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectSlipRater::rateCommissionForTerm(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.COMMISSIONFORTERM", 0.95);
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

double ApacProjectSlipRater::rateCommission(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.COMMISSION", 1.10);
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

double ApacProjectSlipRater::rateLevy(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.LEVY", 1.00);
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

double ApacProjectSlipRater::rateLoading(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.LOADING", 0.85);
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

double ApacProjectSlipRater::rateExcessByRoute(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.EXCESSBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectSlipRater::rateExcessForPeril(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.EXCESSFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectSlipRater::rateSurchargeByRoute(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.SURCHARGEBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectSlipRater::rateSurchargeForPeril(const ApacProjectSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SLIP.SURCHARGEFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
