// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectAdjusterRater::EmeaProjectAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project adjuster");
    }
}

double EmeaProjectAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectAdjusterRater::baseRate(const EmeaProjectAdjusterInput& in) const {
    const double rate = lookup("EMEA_PROJECT_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaProjectAdjusterRater::validate(const EmeaProjectAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaProjectAdjusterRater::rateReserveForPeril(const EmeaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ADJUSTER.RESERVEFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAdjusterRater::rateSurchargeForTerm(const EmeaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ADJUSTER.SURCHARGEFORTERM", 0.85);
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

double EmeaProjectAdjusterRater::rateSurchargeByRoute(const EmeaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ADJUSTER.SURCHARGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAdjusterRater::rateSurchargeByAge(const EmeaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ADJUSTER.SURCHARGEBYAGE", 1.00);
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

double EmeaProjectAdjusterRater::rateCommission(const EmeaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ADJUSTER.COMMISSION", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAdjusterRater::rateCommissionForPeril(const EmeaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ADJUSTER.COMMISSIONFORPERIL", 0.95);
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

double EmeaProjectAdjusterRater::rateBrokerage(const EmeaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ADJUSTER.BROKERAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectAdjusterRater::rateBrokerageForPeril(const EmeaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ADJUSTER.BROKERAGEFORPERIL", 1.25);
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

double EmeaProjectAdjusterRater::rateLoading(const EmeaProjectAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_ADJUSTER.LOADING", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
