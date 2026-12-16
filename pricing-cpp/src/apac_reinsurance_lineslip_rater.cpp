// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceLineslipRater::ApacReinsuranceLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance lineslip");
    }
}

double ApacReinsuranceLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceLineslipRater::baseRate(const ApacReinsuranceLineslipInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceLineslipRater::validate(const ApacReinsuranceLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacReinsuranceLineslipRater::rateSurchargeForTerm(const ApacReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LINESLIP.SURCHARGEFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLineslipRater::rateCommissionByRoute(const ApacReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LINESLIP.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLineslipRater::rateBrokerageForPeril(const ApacReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LINESLIP.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLineslipRater::rateBrokerageForTerm(const ApacReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LINESLIP.BROKERAGEFORTERM", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLineslipRater::rateExcessForTerm(const ApacReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LINESLIP.EXCESSFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLineslipRater::rateExcessByRoute(const ApacReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LINESLIP.EXCESSBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLineslipRater::rateCommissionByAge(const ApacReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LINESLIP.COMMISSIONBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceLineslipRater::rateCommission(const ApacReinsuranceLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_LINESLIP.COMMISSION", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
