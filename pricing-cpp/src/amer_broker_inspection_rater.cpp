// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerInspectionRater::AmerBrokerInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker inspection");
    }
}

double AmerBrokerInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerInspectionRater::baseRate(const AmerBrokerInspectionInput& in) const {
    const double rate = lookup("AMER_BROKER_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerBrokerInspectionRater::validate(const AmerBrokerInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerBrokerInspectionRater::rateExcessByRoute(const AmerBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSPECTION.EXCESSBYROUTE", 1.10);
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

double AmerBrokerInspectionRater::rateCommissionForTerm(const AmerBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSPECTION.COMMISSIONFORTERM", 1.25);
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

double AmerBrokerInspectionRater::rateReserveByAge(const AmerBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSPECTION.RESERVEBYAGE", 1.00);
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

double AmerBrokerInspectionRater::rateSurchargeForTerm(const AmerBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSPECTION.SURCHARGEFORTERM", 0.95);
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

double AmerBrokerInspectionRater::rateExcessByAge(const AmerBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSPECTION.EXCESSBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInspectionRater::rateExcessForPeril(const AmerBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSPECTION.EXCESSFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInspectionRater::rateLevyByClass(const AmerBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSPECTION.LEVYBYCLASS", 0.85);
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

double AmerBrokerInspectionRater::rateDiscountByRoute(const AmerBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSPECTION.DISCOUNTBYROUTE", 0.95);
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

double AmerBrokerInspectionRater::rateLevyForTerm(const AmerBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSPECTION.LEVYFORTERM", 1.00);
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

}  // namespace qnm::pricing
