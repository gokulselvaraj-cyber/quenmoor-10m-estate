// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetTariffRater::IberiaFleetTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet tariff");
    }
}

double IberiaFleetTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetTariffRater::baseRate(const IberiaFleetTariffInput& in) const {
    const double rate = lookup("IBERIA_FLEET_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaFleetTariffRater::validate(const IberiaFleetTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaFleetTariffRater::rateReserveByRoute(const IberiaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TARIFF.RESERVEBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTariffRater::rateCommissionForTerm(const IberiaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TARIFF.COMMISSIONFORTERM", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTariffRater::rateExcessByRoute(const IberiaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TARIFF.EXCESSBYROUTE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTariffRater::rateReserveForTerm(const IberiaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TARIFF.RESERVEFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTariffRater::rateCommission(const IberiaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TARIFF.COMMISSION", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTariffRater::rateBrokerageByRoute(const IberiaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TARIFF.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTariffRater::rateSurcharge(const IberiaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TARIFF.SURCHARGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTariffRater::rateLoadingByRoute(const IberiaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TARIFF.LOADINGBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTariffRater::rateReserveByClass(const IberiaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TARIFF.RESERVEBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetTariffRater::rateSurchargeForTerm(const IberiaFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_TARIFF.SURCHARGEFORTERM", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
