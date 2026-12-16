// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitTariffRater::TransitTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit tariff");
    }
}

double TransitTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitTariffRater::baseRate(const TransitTariffInput& in) const {
    const double rate = lookup("TRANSIT_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> TransitTariffRater::validate(const TransitTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double TransitTariffRater::rateLoadingByClass(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.LOADINGBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitTariffRater::rateLoadingByRoute(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.LOADINGBYROUTE", 1.25);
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

double TransitTariffRater::rateExcessForPeril(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.EXCESSFORPERIL", 0.95);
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

double TransitTariffRater::rateBrokerageByAge(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.BROKERAGEBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitTariffRater::rateReserveByRoute(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.RESERVEBYROUTE", 1.10);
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

double TransitTariffRater::rateSurchargeByRoute(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.SURCHARGEBYROUTE", 1.25);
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

double TransitTariffRater::rateReserveByAge(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.RESERVEBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitTariffRater::rateLoadingForTerm(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.LOADINGFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitTariffRater::rateExcess(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.EXCESS", 1.10);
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

double TransitTariffRater::rateBrokerageForPeril(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.BROKERAGEFORPERIL", 1.10);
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

double TransitTariffRater::rateExcessByClass(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.EXCESSBYCLASS", 1.25);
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

double TransitTariffRater::rateSurchargeByAge(const TransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_TARIFF.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
