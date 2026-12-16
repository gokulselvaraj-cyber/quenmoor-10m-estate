// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreLineslipRater::ApacOffshoreLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore lineslip");
    }
}

double ApacOffshoreLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreLineslipRater::baseRate(const ApacOffshoreLineslipInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacOffshoreLineslipRater::validate(const ApacOffshoreLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacOffshoreLineslipRater::rateLevyByClass(const ApacOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LINESLIP.LEVYBYCLASS", 0.95);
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

double ApacOffshoreLineslipRater::rateLoadingByClass(const ApacOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LINESLIP.LOADINGBYCLASS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLineslipRater::rateCommissionForTerm(const ApacOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LINESLIP.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLineslipRater::rateReserveForTerm(const ApacOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LINESLIP.RESERVEFORTERM", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLineslipRater::rateReserveByAge(const ApacOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LINESLIP.RESERVEBYAGE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreLineslipRater::rateSurcharge(const ApacOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LINESLIP.SURCHARGE", 1.00);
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

double ApacOffshoreLineslipRater::rateLevy(const ApacOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LINESLIP.LEVY", 1.00);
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

double ApacOffshoreLineslipRater::rateExcessByClass(const ApacOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_LINESLIP.EXCESSBYCLASS", 1.10);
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

}  // namespace qnm::pricing
