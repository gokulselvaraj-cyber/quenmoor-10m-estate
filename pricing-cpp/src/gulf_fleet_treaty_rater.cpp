// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetTreatyRater::GulfFleetTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet treaty");
    }
}

double GulfFleetTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetTreatyRater::baseRate(const GulfFleetTreatyInput& in) const {
    const double rate = lookup("GULF_FLEET_TREATY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfFleetTreatyRater::validate(const GulfFleetTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfFleetTreatyRater::rateBrokerageForPeril(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.BROKERAGEFORPERIL", 0.95);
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

double GulfFleetTreatyRater::rateLevyForTerm(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.LEVYFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetTreatyRater::rateExcessByAge(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.EXCESSBYAGE", 1.10);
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

double GulfFleetTreatyRater::rateBrokerageByAge(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.BROKERAGEBYAGE", 1.10);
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

double GulfFleetTreatyRater::rateBrokerage(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.BROKERAGE", 1.00);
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

double GulfFleetTreatyRater::rateDiscountByAge(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.DISCOUNTBYAGE", 0.95);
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

double GulfFleetTreatyRater::rateSurchargeForPeril(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.SURCHARGEFORPERIL", 0.95);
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

double GulfFleetTreatyRater::rateReserveByClass(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.RESERVEBYCLASS", 1.00);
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

double GulfFleetTreatyRater::rateCommissionByClass(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.COMMISSIONBYCLASS", 0.85);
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

double GulfFleetTreatyRater::rateBrokerageByRoute(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.BROKERAGEBYROUTE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetTreatyRater::rateReserveByAge(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.RESERVEBYAGE", 0.95);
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

double GulfFleetTreatyRater::rateCommissionForPeril(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.COMMISSIONFORPERIL", 0.85);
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

double GulfFleetTreatyRater::rateReserveForPeril(const GulfFleetTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_TREATY.RESERVEFORPERIL", 0.95);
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
