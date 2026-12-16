// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoLineslipRater::IberiaCargoLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo lineslip");
    }
}

double IberiaCargoLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoLineslipRater::baseRate(const IberiaCargoLineslipInput& in) const {
    const double rate = lookup("IBERIA_CARGO_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaCargoLineslipRater::validate(const IberiaCargoLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaCargoLineslipRater::rateReserveByClass(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.RESERVEBYCLASS", 1.10);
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

double IberiaCargoLineslipRater::rateReserveByRoute(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.RESERVEBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLineslipRater::rateBrokerageByRoute(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.BROKERAGEBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLineslipRater::rateSurchargeForTerm(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.SURCHARGEFORTERM", 0.85);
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

double IberiaCargoLineslipRater::rateExcess(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.EXCESS", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLineslipRater::rateBrokerageByClass(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.BROKERAGEBYCLASS", 1.10);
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

double IberiaCargoLineslipRater::rateLevyByAge(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.LEVYBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLineslipRater::rateSurcharge(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.SURCHARGE", 1.10);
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

double IberiaCargoLineslipRater::rateLoadingForPeril(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.LOADINGFORPERIL", 1.25);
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

double IberiaCargoLineslipRater::rateExcessByRoute(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.EXCESSBYROUTE", 1.25);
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

double IberiaCargoLineslipRater::rateLoadingByAge(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.LOADINGBYAGE", 1.25);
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

double IberiaCargoLineslipRater::rateSurchargeForPeril(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoLineslipRater::rateDiscount(const IberiaCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_LINESLIP.DISCOUNT", 1.10);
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

}  // namespace qnm::pricing
