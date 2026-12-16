// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceDepotRater::AmerReinsuranceDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance depot");
    }
}

double AmerReinsuranceDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceDepotRater::baseRate(const AmerReinsuranceDepotInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerReinsuranceDepotRater::validate(const AmerReinsuranceDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerReinsuranceDepotRater::rateLoadingByClass(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.LOADINGBYCLASS", 1.10);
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

double AmerReinsuranceDepotRater::rateReserveForPeril(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.RESERVEFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDepotRater::rateBrokerageByRoute(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.BROKERAGEBYROUTE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDepotRater::rateDiscountByRoute(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.DISCOUNTBYROUTE", 0.95);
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

double AmerReinsuranceDepotRater::rateBrokerage(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.BROKERAGE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDepotRater::rateLoading(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.LOADING", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDepotRater::rateCommissionByRoute(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.COMMISSIONBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDepotRater::rateLoadingByAge(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.LOADINGBYAGE", 0.95);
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

double AmerReinsuranceDepotRater::rateLoadingForPeril(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.LOADINGFORPERIL", 1.25);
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

double AmerReinsuranceDepotRater::rateBrokerageByAge(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.BROKERAGEBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceDepotRater::rateSurchargeByAge(const AmerReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_DEPOT.SURCHARGEBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
