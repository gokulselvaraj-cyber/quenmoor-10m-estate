// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceLineslipRater::ReinsuranceLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance lineslip");
    }
}

double ReinsuranceLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceLineslipRater::baseRate(const ReinsuranceLineslipInput& in) const {
    const double rate = lookup("REINSURANCE_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ReinsuranceLineslipRater::validate(const ReinsuranceLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ReinsuranceLineslipRater::rateLoadingForPeril(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.LOADINGFORPERIL", 1.10);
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

double ReinsuranceLineslipRater::rateLoadingByClass(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.LOADINGBYCLASS", 0.95);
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

double ReinsuranceLineslipRater::rateCommissionForTerm(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.COMMISSIONFORTERM", 1.25);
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

double ReinsuranceLineslipRater::rateDiscountByClass(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.DISCOUNTBYCLASS", 1.25);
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

double ReinsuranceLineslipRater::rateBrokerageByClass(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.BROKERAGEBYCLASS", 1.25);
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

double ReinsuranceLineslipRater::rateLevyForPeril(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.LEVYFORPERIL", 0.95);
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

double ReinsuranceLineslipRater::rateLoadingForTerm(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.LOADINGFORTERM", 1.00);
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

double ReinsuranceLineslipRater::rateExcessByAge(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.EXCESSBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLineslipRater::rateSurchargeByRoute(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.SURCHARGEBYROUTE", 1.10);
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

double ReinsuranceLineslipRater::rateBrokerageByAge(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.BROKERAGEBYAGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceLineslipRater::rateCommissionByRoute(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.COMMISSIONBYROUTE", 0.85);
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

double ReinsuranceLineslipRater::rateBrokerage(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.BROKERAGE", 1.25);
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

double ReinsuranceLineslipRater::rateReserve(const ReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_LINESLIP.RESERVE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
