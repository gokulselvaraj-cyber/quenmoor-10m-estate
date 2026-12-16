// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandInstalmentRater::ApacInlandInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland instalment");
    }
}

double ApacInlandInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandInstalmentRater::baseRate(const ApacInlandInstalmentInput& in) const {
    const double rate = lookup("APAC_INLAND_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacInlandInstalmentRater::validate(const ApacInlandInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacInlandInstalmentRater::rateCommissionForPeril(const ApacInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSTALMENT.COMMISSIONFORPERIL", 0.95);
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

double ApacInlandInstalmentRater::rateExcessByClass(const ApacInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSTALMENT.EXCESSBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInstalmentRater::rateLevyForPeril(const ApacInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSTALMENT.LEVYFORPERIL", 1.25);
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

double ApacInlandInstalmentRater::rateLoadingForTerm(const ApacInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSTALMENT.LOADINGFORTERM", 1.25);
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

}  // namespace qnm::pricing
