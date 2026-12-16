// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetInsuredRater::GulfFleetInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet insured");
    }
}

double GulfFleetInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetInsuredRater::baseRate(const GulfFleetInsuredInput& in) const {
    const double rate = lookup("GULF_FLEET_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfFleetInsuredRater::validate(const GulfFleetInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double GulfFleetInsuredRater::rateBrokerageByRoute(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetInsuredRater::rateDiscountForPeril(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.DISCOUNTFORPERIL", 1.25);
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

double GulfFleetInsuredRater::rateBrokerageByClass(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.BROKERAGEBYCLASS", 0.95);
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

double GulfFleetInsuredRater::rateDiscountByRoute(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.DISCOUNTBYROUTE", 0.95);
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

double GulfFleetInsuredRater::rateDiscountForTerm(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.DISCOUNTFORTERM", 1.25);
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

double GulfFleetInsuredRater::rateSurchargeByAge(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.SURCHARGEBYAGE", 1.10);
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

double GulfFleetInsuredRater::rateCommission(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.COMMISSION", 1.00);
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

double GulfFleetInsuredRater::rateLevyForTerm(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.LEVYFORTERM", 0.95);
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

double GulfFleetInsuredRater::rateLevyForPeril(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.LEVYFORPERIL", 1.25);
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

double GulfFleetInsuredRater::rateBrokerageForTerm(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.BROKERAGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetInsuredRater::rateReserveByRoute(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.RESERVEBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetInsuredRater::rateSurchargeByClass(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.SURCHARGEBYCLASS", 0.85);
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

double GulfFleetInsuredRater::rateLoadingForPeril(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.LOADINGFORPERIL", 1.10);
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

double GulfFleetInsuredRater::rateCommissionByAge(const GulfFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_INSURED.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
