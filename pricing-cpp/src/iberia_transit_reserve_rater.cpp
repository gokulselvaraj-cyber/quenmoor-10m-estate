// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitReserveRater::IberiaTransitReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit reserve");
    }
}

double IberiaTransitReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitReserveRater::baseRate(const IberiaTransitReserveInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaTransitReserveRater::validate(const IberiaTransitReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaTransitReserveRater::rateCommissionByClass(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.COMMISSIONBYCLASS", 0.95);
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

double IberiaTransitReserveRater::rateBrokerageByClass(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.BROKERAGEBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitReserveRater::rateBrokerage(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.BROKERAGE", 0.85);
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

double IberiaTransitReserveRater::rateDiscountForPeril(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitReserveRater::rateBrokerageForTerm(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.BROKERAGEFORTERM", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitReserveRater::rateLoadingByRoute(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.LOADINGBYROUTE", 1.25);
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

double IberiaTransitReserveRater::rateReserveForTerm(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.RESERVEFORTERM", 0.85);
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

double IberiaTransitReserveRater::rateSurchargeByClass(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.SURCHARGEBYCLASS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitReserveRater::rateReserve(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.RESERVE", 1.00);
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

double IberiaTransitReserveRater::rateExcessByClass(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.EXCESSBYCLASS", 1.25);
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

double IberiaTransitReserveRater::rateReserveByClass(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.RESERVEBYCLASS", 1.25);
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

double IberiaTransitReserveRater::rateBrokerageByRoute(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.BROKERAGEBYROUTE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitReserveRater::rateSurcharge(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.SURCHARGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitReserveRater::rateExcessForPeril(const IberiaTransitReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_RESERVE.EXCESSFORPERIL", 1.10);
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

}  // namespace qnm::pricing
