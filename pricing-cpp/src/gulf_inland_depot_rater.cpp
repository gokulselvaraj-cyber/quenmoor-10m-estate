// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandDepotRater::GulfInlandDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland depot");
    }
}

double GulfInlandDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandDepotRater::baseRate(const GulfInlandDepotInput& in) const {
    const double rate = lookup("GULF_INLAND_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfInlandDepotRater::validate(const GulfInlandDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfInlandDepotRater::rateCommissionForTerm(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.COMMISSIONFORTERM", 1.10);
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

double GulfInlandDepotRater::rateExcessForPeril(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.EXCESSFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDepotRater::rateSurchargeForTerm(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.SURCHARGEFORTERM", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDepotRater::rateSurcharge(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.SURCHARGE", 1.25);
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

double GulfInlandDepotRater::rateSurchargeByRoute(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.SURCHARGEBYROUTE", 1.25);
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

double GulfInlandDepotRater::rateSurchargeForPeril(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.SURCHARGEFORPERIL", 0.85);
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

double GulfInlandDepotRater::rateLevyByAge(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.LEVYBYAGE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDepotRater::rateSurchargeByAge(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.SURCHARGEBYAGE", 1.25);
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

double GulfInlandDepotRater::rateLoadingForPeril(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.LOADINGFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandDepotRater::rateLevyForTerm(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.LEVYFORTERM", 0.95);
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

double GulfInlandDepotRater::rateExcessByAge(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.EXCESSBYAGE", 0.85);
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

double GulfInlandDepotRater::rateExcessByRoute(const GulfInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_DEPOT.EXCESSBYROUTE", 1.10);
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

}  // namespace qnm::pricing
