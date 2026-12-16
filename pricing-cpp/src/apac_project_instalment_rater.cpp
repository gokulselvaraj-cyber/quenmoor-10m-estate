// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectInstalmentRater::ApacProjectInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project instalment");
    }
}

double ApacProjectInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectInstalmentRater::baseRate(const ApacProjectInstalmentInput& in) const {
    const double rate = lookup("APAC_PROJECT_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacProjectInstalmentRater::validate(const ApacProjectInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacProjectInstalmentRater::rateReserveByRoute(const ApacProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSTALMENT.RESERVEBYROUTE", 1.25);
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

double ApacProjectInstalmentRater::rateLoadingByAge(const ApacProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSTALMENT.LOADINGBYAGE", 1.25);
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

double ApacProjectInstalmentRater::rateExcessByRoute(const ApacProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSTALMENT.EXCESSBYROUTE", 0.95);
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

double ApacProjectInstalmentRater::rateReserveForTerm(const ApacProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSTALMENT.RESERVEFORTERM", 0.95);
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

double ApacProjectInstalmentRater::rateSurchargeByRoute(const ApacProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSTALMENT.SURCHARGEBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectInstalmentRater::rateSurchargeByAge(const ApacProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_INSTALMENT.SURCHARGEBYAGE", 1.10);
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
