// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_fleet_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfFleetExcessRater::GulfFleetExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf fleet excess");
    }
}

double GulfFleetExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfFleetExcessRater::baseRate(const GulfFleetExcessInput& in) const {
    const double rate = lookup("GULF_FLEET_EXCESS.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfFleetExcessRater::validate(const GulfFleetExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfFleetExcessRater::rateSurcharge(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.SURCHARGE", 0.95);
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

double GulfFleetExcessRater::rateLevyForPeril(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.LEVYFORPERIL", 0.85);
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

double GulfFleetExcessRater::rateSurchargeForPeril(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.SURCHARGEFORPERIL", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExcessRater::rateExcessForTerm(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.EXCESSFORTERM", 1.25);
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

double GulfFleetExcessRater::rateSurchargeByClass(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.SURCHARGEBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExcessRater::rateBrokerage(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.BROKERAGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExcessRater::rateReserveByAge(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.RESERVEBYAGE", 1.10);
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

double GulfFleetExcessRater::rateLevyByRoute(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.LEVYBYROUTE", 0.95);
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

double GulfFleetExcessRater::rateBrokerageForTerm(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.BROKERAGEFORTERM", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfFleetExcessRater::rateLoadingByRoute(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.LOADINGBYROUTE", 1.25);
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

double GulfFleetExcessRater::rateSurchargeByAge(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.SURCHARGEBYAGE", 1.00);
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

double GulfFleetExcessRater::rateBrokerageForPeril(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.BROKERAGEFORPERIL", 0.95);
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

double GulfFleetExcessRater::rateCommissionForTerm(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.COMMISSIONFORTERM", 0.95);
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

double GulfFleetExcessRater::rateLoading(const GulfFleetExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_FLEET_EXCESS.LOADING", 1.25);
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

}  // namespace qnm::pricing
