// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityCessionRater::LiabilityCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability cession");
    }
}

double LiabilityCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityCessionRater::baseRate(const LiabilityCessionInput& in) const {
    const double rate = lookup("LIABILITY_CESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> LiabilityCessionRater::validate(const LiabilityCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double LiabilityCessionRater::rateExcessByAge(const LiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CESSION.EXCESSBYAGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCessionRater::rateCommissionByAge(const LiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CESSION.COMMISSIONBYAGE", 1.00);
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

double LiabilityCessionRater::rateBrokerageByRoute(const LiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CESSION.BROKERAGEBYROUTE", 1.00);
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

double LiabilityCessionRater::rateReserve(const LiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CESSION.RESERVE", 1.10);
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

double LiabilityCessionRater::rateLevy(const LiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CESSION.LEVY", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCessionRater::rateExcessForTerm(const LiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CESSION.EXCESSFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCessionRater::rateReserveByRoute(const LiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CESSION.RESERVEBYROUTE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCessionRater::rateSurchargeForPeril(const LiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CESSION.SURCHARGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
