// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineInstalmentRater::IberiaMarineInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine instalment");
    }
}

double IberiaMarineInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineInstalmentRater::baseRate(const IberiaMarineInstalmentInput& in) const {
    const double rate = lookup("IBERIA_MARINE_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaMarineInstalmentRater::validate(const IberiaMarineInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaMarineInstalmentRater::rateDiscountForPeril(const IberiaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSTALMENT.DISCOUNTFORPERIL", 0.95);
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

double IberiaMarineInstalmentRater::rateCommissionByAge(const IberiaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSTALMENT.COMMISSIONBYAGE", 0.85);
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

double IberiaMarineInstalmentRater::rateReserveForTerm(const IberiaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSTALMENT.RESERVEFORTERM", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInstalmentRater::rateBrokerageByClass(const IberiaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSTALMENT.BROKERAGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
