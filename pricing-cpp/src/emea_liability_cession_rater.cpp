// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityCessionRater::EmeaLiabilityCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability cession");
    }
}

double EmeaLiabilityCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityCessionRater::baseRate(const EmeaLiabilityCessionInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_CESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaLiabilityCessionRater::validate(const EmeaLiabilityCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaLiabilityCessionRater::rateDiscountByClass(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.DISCOUNTBYCLASS", 0.85);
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

double EmeaLiabilityCessionRater::rateCommission(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.COMMISSION", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCessionRater::rateExcessByClass(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.EXCESSBYCLASS", 0.85);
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

double EmeaLiabilityCessionRater::rateBrokerageByClass(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.BROKERAGEBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCessionRater::rateLoading(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.LOADING", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCessionRater::rateLevyForPeril(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.LEVYFORPERIL", 1.10);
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

double EmeaLiabilityCessionRater::rateLevyForTerm(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.LEVYFORTERM", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCessionRater::rateReserveByClass(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.RESERVEBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityCessionRater::rateReserveByRoute(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.RESERVEBYROUTE", 1.10);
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

double EmeaLiabilityCessionRater::rateBrokerageByRoute(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.BROKERAGEBYROUTE", 0.85);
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

double EmeaLiabilityCessionRater::rateSurcharge(const EmeaLiabilityCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CESSION.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
