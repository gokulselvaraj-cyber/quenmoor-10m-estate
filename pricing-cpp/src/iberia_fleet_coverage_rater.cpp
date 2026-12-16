// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetCoverageRater::IberiaFleetCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet coverage");
    }
}

double IberiaFleetCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetCoverageRater::baseRate(const IberiaFleetCoverageInput& in) const {
    const double rate = lookup("IBERIA_FLEET_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaFleetCoverageRater::validate(const IberiaFleetCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaFleetCoverageRater::rateDiscountByClass(const IberiaFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COVERAGE.DISCOUNTBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCoverageRater::rateExcessByRoute(const IberiaFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COVERAGE.EXCESSBYROUTE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCoverageRater::rateBrokerageForPeril(const IberiaFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COVERAGE.BROKERAGEFORPERIL", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCoverageRater::rateReserveForPeril(const IberiaFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COVERAGE.RESERVEFORPERIL", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCoverageRater::rateSurchargeByClass(const IberiaFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COVERAGE.SURCHARGEBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCoverageRater::rateLoading(const IberiaFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COVERAGE.LOADING", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCoverageRater::rateBrokerageByRoute(const IberiaFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COVERAGE.BROKERAGEBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCoverageRater::rateExcessForTerm(const IberiaFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COVERAGE.EXCESSFORTERM", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCoverageRater::rateCommissionByAge(const IberiaFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COVERAGE.COMMISSIONBYAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetCoverageRater::rateSurcharge(const IberiaFleetCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_COVERAGE.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
