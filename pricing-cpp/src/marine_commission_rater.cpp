// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineCommissionRater::MarineCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine commission");
    }
}

double MarineCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineCommissionRater::baseRate(const MarineCommissionInput& in) const {
    const double rate = lookup("MARINE_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> MarineCommissionRater::validate(const MarineCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double MarineCommissionRater::rateLevyForPeril(const MarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COMMISSION.LEVYFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCommissionRater::rateDiscountByRoute(const MarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COMMISSION.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCommissionRater::rateReserveForTerm(const MarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COMMISSION.RESERVEFORTERM", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCommissionRater::rateReserve(const MarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COMMISSION.RESERVE", 0.85);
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

double MarineCommissionRater::rateLoadingForTerm(const MarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COMMISSION.LOADINGFORTERM", 0.85);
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

double MarineCommissionRater::rateBrokerageByRoute(const MarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COMMISSION.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCommissionRater::rateExcessForPeril(const MarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COMMISSION.EXCESSFORPERIL", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCommissionRater::rateBrokerageForTerm(const MarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COMMISSION.BROKERAGEFORTERM", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCommissionRater::rateCommissionForPeril(const MarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COMMISSION.COMMISSIONFORPERIL", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
