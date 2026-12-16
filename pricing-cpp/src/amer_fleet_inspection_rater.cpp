// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetInspectionRater::AmerFleetInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet inspection");
    }
}

double AmerFleetInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetInspectionRater::baseRate(const AmerFleetInspectionInput& in) const {
    const double rate = lookup("AMER_FLEET_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerFleetInspectionRater::validate(const AmerFleetInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerFleetInspectionRater::rateSurchargeForTerm(const AmerFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSPECTION.SURCHARGEFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetInspectionRater::rateReserveByClass(const AmerFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSPECTION.RESERVEBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetInspectionRater::rateExcess(const AmerFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSPECTION.EXCESS", 1.10);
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

double AmerFleetInspectionRater::rateCommissionByAge(const AmerFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSPECTION.COMMISSIONBYAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetInspectionRater::rateSurchargeForPeril(const AmerFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSPECTION.SURCHARGEFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetInspectionRater::rateLoadingByClass(const AmerFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSPECTION.LOADINGBYCLASS", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetInspectionRater::rateBrokerageByRoute(const AmerFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSPECTION.BROKERAGEBYROUTE", 0.95);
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

double AmerFleetInspectionRater::rateCommissionByRoute(const AmerFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSPECTION.COMMISSIONBYROUTE", 0.85);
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

double AmerFleetInspectionRater::rateCommission(const AmerFleetInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_INSPECTION.COMMISSION", 1.10);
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

}  // namespace qnm::pricing
