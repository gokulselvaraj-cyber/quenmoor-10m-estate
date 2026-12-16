// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineWarrantyRater::IberiaMarineWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine warranty");
    }
}

double IberiaMarineWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineWarrantyRater::baseRate(const IberiaMarineWarrantyInput& in) const {
    const double rate = lookup("IBERIA_MARINE_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaMarineWarrantyRater::validate(const IberiaMarineWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaMarineWarrantyRater::rateExcessForTerm(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.EXCESSFORTERM", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineWarrantyRater::rateLoading(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.LOADING", 0.85);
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

double IberiaMarineWarrantyRater::rateLevyByAge(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.LEVYBYAGE", 0.95);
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

double IberiaMarineWarrantyRater::rateLoadingByAge(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.LOADINGBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineWarrantyRater::rateSurchargeByClass(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.SURCHARGEBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineWarrantyRater::rateDiscountByRoute(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.DISCOUNTBYROUTE", 0.85);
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

double IberiaMarineWarrantyRater::rateBrokerageByAge(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.BROKERAGEBYAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineWarrantyRater::rateLoadingForTerm(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.LOADINGFORTERM", 1.00);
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

double IberiaMarineWarrantyRater::rateReserveForPeril(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.RESERVEFORPERIL", 0.85);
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

double IberiaMarineWarrantyRater::rateSurchargeForPeril(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.SURCHARGEFORPERIL", 1.25);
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

double IberiaMarineWarrantyRater::rateBrokerageForTerm(const IberiaMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_WARRANTY.BROKERAGEFORTERM", 0.85);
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
