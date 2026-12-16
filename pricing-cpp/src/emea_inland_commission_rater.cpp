// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandCommissionRater::EmeaInlandCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland commission");
    }
}

double EmeaInlandCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandCommissionRater::baseRate(const EmeaInlandCommissionInput& in) const {
    const double rate = lookup("EMEA_INLAND_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaInlandCommissionRater::validate(const EmeaInlandCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaInlandCommissionRater::rateCommission(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.COMMISSION", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCommissionRater::rateSurchargeByClass(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.SURCHARGEBYCLASS", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCommissionRater::rateLoadingForTerm(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.LOADINGFORTERM", 0.85);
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

double EmeaInlandCommissionRater::rateLoading(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.LOADING", 1.25);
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

double EmeaInlandCommissionRater::rateBrokerageForTerm(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.BROKERAGEFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCommissionRater::rateLevyByRoute(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.LEVYBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandCommissionRater::rateLevyByAge(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.LEVYBYAGE", 0.85);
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

double EmeaInlandCommissionRater::rateDiscountForTerm(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.DISCOUNTFORTERM", 1.00);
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

double EmeaInlandCommissionRater::rateSurchargeForTerm(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.SURCHARGEFORTERM", 1.25);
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

double EmeaInlandCommissionRater::rateReserveForTerm(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.RESERVEFORTERM", 1.10);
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

double EmeaInlandCommissionRater::rateSurchargeByRoute(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.SURCHARGEBYROUTE", 1.00);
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

double EmeaInlandCommissionRater::rateExcessForPeril(const EmeaInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_COMMISSION.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
