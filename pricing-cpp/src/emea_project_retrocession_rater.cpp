// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectRetrocessionRater::EmeaProjectRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project retrocession");
    }
}

double EmeaProjectRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectRetrocessionRater::baseRate(const EmeaProjectRetrocessionInput& in) const {
    const double rate = lookup("EMEA_PROJECT_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaProjectRetrocessionRater::validate(const EmeaProjectRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaProjectRetrocessionRater::rateLoadingByAge(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.LOADINGBYAGE", 1.00);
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

double EmeaProjectRetrocessionRater::rateBrokerageForPeril(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateDiscountForPeril(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.DISCOUNTFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateLevyByAge(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.LEVYBYAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateDiscount(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.DISCOUNT", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateExcess(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.EXCESS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateLoadingByRoute(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.LOADINGBYROUTE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateLoadingForPeril(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.LOADINGFORPERIL", 0.85);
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

double EmeaProjectRetrocessionRater::rateReserveForPeril(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.RESERVEFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateBrokerageByClass(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.BROKERAGEBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateLevyByRoute(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.LEVYBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateBrokerage(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.BROKERAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateExcessForTerm(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRetrocessionRater::rateSurchargeByAge(const EmeaProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_RETROCESSION.SURCHARGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
