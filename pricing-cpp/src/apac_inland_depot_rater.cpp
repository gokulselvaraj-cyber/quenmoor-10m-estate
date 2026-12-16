// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandDepotRater::ApacInlandDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland depot");
    }
}

double ApacInlandDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandDepotRater::baseRate(const ApacInlandDepotInput& in) const {
    const double rate = lookup("APAC_INLAND_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacInlandDepotRater::validate(const ApacInlandDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacInlandDepotRater::rateLoadingByClass(const ApacInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEPOT.LOADINGBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDepotRater::rateBrokerageForTerm(const ApacInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEPOT.BROKERAGEFORTERM", 1.10);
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

double ApacInlandDepotRater::rateCommissionByAge(const ApacInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEPOT.COMMISSIONBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDepotRater::rateDiscount(const ApacInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEPOT.DISCOUNT", 0.95);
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

double ApacInlandDepotRater::rateExcessByClass(const ApacInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEPOT.EXCESSBYCLASS", 1.00);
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

double ApacInlandDepotRater::rateCommissionForTerm(const ApacInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEPOT.COMMISSIONFORTERM", 1.10);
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

double ApacInlandDepotRater::rateCommissionByClass(const ApacInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEPOT.COMMISSIONBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDepotRater::rateSurchargeByClass(const ApacInlandDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEPOT.SURCHARGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
