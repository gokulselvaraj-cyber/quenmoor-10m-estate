// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectVesselRater::IberiaProjectVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project vessel");
    }
}

double IberiaProjectVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectVesselRater::baseRate(const IberiaProjectVesselInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaProjectVesselRater::validate(const IberiaProjectVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaProjectVesselRater::rateCommissionByRoute(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.COMMISSIONBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateCommissionByAge(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.COMMISSIONBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateLoading(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.LOADING", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateLevyByRoute(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.LEVYBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateReserveByClass(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.RESERVEBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateLoadingByAge(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.LOADINGBYAGE", 0.95);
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

double IberiaProjectVesselRater::rateLevyForTerm(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.LEVYFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateReserveByAge(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.RESERVEBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateBrokerageByAge(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.BROKERAGEBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateDiscountForPeril(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateLevy(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.LEVY", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateExcess(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.EXCESS", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectVesselRater::rateBrokerage(const IberiaProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_VESSEL.BROKERAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
