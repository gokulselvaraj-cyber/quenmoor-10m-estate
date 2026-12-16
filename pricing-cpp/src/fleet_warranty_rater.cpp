// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetWarrantyRater::FleetWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet warranty");
    }
}

double FleetWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetWarrantyRater::baseRate(const FleetWarrantyInput& in) const {
    const double rate = lookup("FLEET_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> FleetWarrantyRater::validate(const FleetWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double FleetWarrantyRater::rateSurchargeByAge(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.SURCHARGEBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetWarrantyRater::rateSurchargeByClass(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.SURCHARGEBYCLASS", 1.10);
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

double FleetWarrantyRater::rateLoadingByRoute(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.LOADINGBYROUTE", 1.10);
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

double FleetWarrantyRater::rateBrokerage(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.BROKERAGE", 1.25);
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

double FleetWarrantyRater::rateDiscountForPeril(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetWarrantyRater::rateExcess(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.EXCESS", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetWarrantyRater::rateBrokerageByClass(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.BROKERAGEBYCLASS", 1.00);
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

double FleetWarrantyRater::rateExcessForPeril(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.EXCESSFORPERIL", 1.00);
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

double FleetWarrantyRater::rateDiscountByClass(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.DISCOUNTBYCLASS", 1.25);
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

double FleetWarrantyRater::rateReserveByRoute(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.RESERVEBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetWarrantyRater::rateLevy(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.LEVY", 0.95);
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

double FleetWarrantyRater::rateLevyByRoute(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.LEVYBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetWarrantyRater::rateCommission(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.COMMISSION", 0.85);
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

double FleetWarrantyRater::rateDiscount(const FleetWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_WARRANTY.DISCOUNT", 1.00);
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

}  // namespace qnm::pricing
