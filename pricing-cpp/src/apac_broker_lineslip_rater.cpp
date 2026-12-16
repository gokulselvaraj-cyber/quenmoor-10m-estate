// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerLineslipRater::ApacBrokerLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker lineslip");
    }
}

double ApacBrokerLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerLineslipRater::baseRate(const ApacBrokerLineslipInput& in) const {
    const double rate = lookup("APAC_BROKER_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacBrokerLineslipRater::validate(const ApacBrokerLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacBrokerLineslipRater::rateBrokerageByRoute(const ApacBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LINESLIP.BROKERAGEBYROUTE", 0.85);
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

double ApacBrokerLineslipRater::rateCommissionForPeril(const ApacBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LINESLIP.COMMISSIONFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerLineslipRater::rateSurcharge(const ApacBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LINESLIP.SURCHARGE", 0.95);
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

double ApacBrokerLineslipRater::rateBrokerageByClass(const ApacBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LINESLIP.BROKERAGEBYCLASS", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerLineslipRater::rateCommission(const ApacBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LINESLIP.COMMISSION", 1.25);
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

double ApacBrokerLineslipRater::rateSurchargeForPeril(const ApacBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LINESLIP.SURCHARGEFORPERIL", 1.10);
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

double ApacBrokerLineslipRater::rateReserveByAge(const ApacBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LINESLIP.RESERVEBYAGE", 1.25);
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

double ApacBrokerLineslipRater::rateCommissionByAge(const ApacBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LINESLIP.COMMISSIONBYAGE", 0.95);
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

double ApacBrokerLineslipRater::rateSurchargeForTerm(const ApacBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LINESLIP.SURCHARGEFORTERM", 1.00);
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

double ApacBrokerLineslipRater::rateBrokerageByAge(const ApacBrokerLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_LINESLIP.BROKERAGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
