// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectRouteRater::EmeaProjectRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project route");
    }
}

double EmeaProjectRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectRouteRater::baseRate(const EmeaProjectRouteInput& in) const {
    const double rate = lookup("EMEA_PROJECT_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaProjectRouteRater::validate(const EmeaProjectRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaProjectRouteRater::rateLoadingByRoute(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.LOADINGBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRouteRater::rateBrokerage(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.BROKERAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRouteRater::rateExcessByClass(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.EXCESSBYCLASS", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRouteRater::rateCommissionByClass(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.COMMISSIONBYCLASS", 0.95);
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

double EmeaProjectRouteRater::rateCommissionForTerm(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.COMMISSIONFORTERM", 1.00);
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

double EmeaProjectRouteRater::rateReserveByAge(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.RESERVEBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRouteRater::rateDiscountByClass(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.DISCOUNTBYCLASS", 0.85);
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

double EmeaProjectRouteRater::rateBrokerageByClass(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.BROKERAGEBYCLASS", 1.10);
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

double EmeaProjectRouteRater::rateCommissionByAge(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.COMMISSIONBYAGE", 0.95);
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

double EmeaProjectRouteRater::rateSurchargeByAge(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.SURCHARGEBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRouteRater::rateExcess(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.EXCESS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectRouteRater::rateReserveForPeril(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.RESERVEFORPERIL", 0.95);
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

double EmeaProjectRouteRater::rateSurchargeForPeril(const EmeaProjectRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ROUTE.SURCHARGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
