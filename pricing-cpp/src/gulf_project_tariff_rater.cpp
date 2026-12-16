// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectTariffRater::GulfProjectTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project tariff");
    }
}

double GulfProjectTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectTariffRater::baseRate(const GulfProjectTariffInput& in) const {
    const double rate = lookup("GULF_PROJECT_TARIFF.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfProjectTariffRater::validate(const GulfProjectTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfProjectTariffRater::rateReserveForTerm(const GulfProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_TARIFF.RESERVEFORTERM", 1.25);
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

double GulfProjectTariffRater::rateLevyForPeril(const GulfProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_TARIFF.LEVYFORPERIL", 1.25);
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

double GulfProjectTariffRater::rateExcessByRoute(const GulfProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_TARIFF.EXCESSBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectTariffRater::rateLevy(const GulfProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_TARIFF.LEVY", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectTariffRater::rateCommissionByClass(const GulfProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_TARIFF.COMMISSIONBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectTariffRater::rateExcessForTerm(const GulfProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_TARIFF.EXCESSFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectTariffRater::rateLoadingByClass(const GulfProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_TARIFF.LOADINGBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
