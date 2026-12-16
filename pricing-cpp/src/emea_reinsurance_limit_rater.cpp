// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceLimitRater::EmeaReinsuranceLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance limit");
    }
}

double EmeaReinsuranceLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceLimitRater::baseRate(const EmeaReinsuranceLimitInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_LIMIT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceLimitRater::validate(const EmeaReinsuranceLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaReinsuranceLimitRater::rateExcess(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.EXCESS", 0.95);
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

double EmeaReinsuranceLimitRater::rateExcessByRoute(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.EXCESSBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLimitRater::rateLoadingForTerm(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.LOADINGFORTERM", 1.10);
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

double EmeaReinsuranceLimitRater::rateReserveByClass(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.RESERVEBYCLASS", 0.85);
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

double EmeaReinsuranceLimitRater::rateExcessForTerm(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.EXCESSFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLimitRater::rateLoadingByClass(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.LOADINGBYCLASS", 1.00);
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

double EmeaReinsuranceLimitRater::rateBrokerageByAge(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.BROKERAGEBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLimitRater::rateBrokerageByClass(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLimitRater::rateCommission(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.COMMISSION", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLimitRater::rateCommissionForPeril(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.COMMISSIONFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLimitRater::rateBrokerageForTerm(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.BROKERAGEFORTERM", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLimitRater::rateLoading(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.LOADING", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceLimitRater::rateSurchargeByAge(const EmeaReinsuranceLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_LIMIT.SURCHARGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
