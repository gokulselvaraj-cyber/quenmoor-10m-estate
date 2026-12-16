// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineBinderRater::IberiaMarineBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine binder");
    }
}

double IberiaMarineBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineBinderRater::baseRate(const IberiaMarineBinderInput& in) const {
    const double rate = lookup("IBERIA_MARINE_BINDER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaMarineBinderRater::validate(const IberiaMarineBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaMarineBinderRater::rateLevyForPeril(const IberiaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BINDER.LEVYFORPERIL", 1.25);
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

double IberiaMarineBinderRater::rateBrokerageForTerm(const IberiaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BINDER.BROKERAGEFORTERM", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineBinderRater::rateReserve(const IberiaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BINDER.RESERVE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineBinderRater::rateSurchargeByClass(const IberiaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BINDER.SURCHARGEBYCLASS", 1.25);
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

double IberiaMarineBinderRater::rateSurchargeForTerm(const IberiaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BINDER.SURCHARGEFORTERM", 0.85);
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

double IberiaMarineBinderRater::rateDiscountByAge(const IberiaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BINDER.DISCOUNTBYAGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineBinderRater::rateLevyByRoute(const IberiaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BINDER.LEVYBYROUTE", 0.95);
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

double IberiaMarineBinderRater::rateExcessByClass(const IberiaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BINDER.EXCESSBYCLASS", 1.00);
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

double IberiaMarineBinderRater::rateBrokerageByRoute(const IberiaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BINDER.BROKERAGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
