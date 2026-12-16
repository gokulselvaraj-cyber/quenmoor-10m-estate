// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitAccumulationRater::IberiaTransitAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit accumulation");
    }
}

double IberiaTransitAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitAccumulationRater::baseRate(const IberiaTransitAccumulationInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaTransitAccumulationRater::validate(const IberiaTransitAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaTransitAccumulationRater::rateReserveByAge(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.RESERVEBYAGE", 0.95);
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

double IberiaTransitAccumulationRater::rateDiscountForPeril(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.DISCOUNTFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAccumulationRater::rateCommission(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.COMMISSION", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAccumulationRater::rateSurchargeByClass(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.SURCHARGEBYCLASS", 1.25);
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

double IberiaTransitAccumulationRater::rateDiscountByRoute(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.DISCOUNTBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAccumulationRater::rateLoadingByRoute(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.LOADINGBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAccumulationRater::rateSurchargeByAge(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.SURCHARGEBYAGE", 1.25);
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

double IberiaTransitAccumulationRater::rateReserveForTerm(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.RESERVEFORTERM", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAccumulationRater::rateBrokerage(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.BROKERAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitAccumulationRater::rateLevyByRoute(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.LEVYBYROUTE", 0.95);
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

double IberiaTransitAccumulationRater::rateBrokerageByAge(const IberiaTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_ACCUMULATION.BROKERAGEBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
