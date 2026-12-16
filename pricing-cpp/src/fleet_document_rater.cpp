// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/fleet_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

FleetDocumentRater::FleetDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for fleet document");
    }
}

double FleetDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double FleetDocumentRater::baseRate(const FleetDocumentInput& in) const {
    const double rate = lookup("FLEET_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> FleetDocumentRater::validate(const FleetDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double FleetDocumentRater::rateCommissionByClass(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.COMMISSIONBYCLASS", 0.85);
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

double FleetDocumentRater::rateBrokerageForTerm(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.BROKERAGEFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDocumentRater::rateDiscountForPeril(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.DISCOUNTFORPERIL", 0.85);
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

double FleetDocumentRater::rateLoadingByAge(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.LOADINGBYAGE", 0.85);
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

double FleetDocumentRater::rateLevy(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.LEVY", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDocumentRater::rateExcessByRoute(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.EXCESSBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDocumentRater::rateBrokerageByAge(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.BROKERAGEBYAGE", 0.85);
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

double FleetDocumentRater::rateSurchargeForPeril(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.SURCHARGEFORPERIL", 1.25);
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

double FleetDocumentRater::rateLoadingForTerm(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.LOADINGFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDocumentRater::rateCommissionForTerm(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.COMMISSIONFORTERM", 1.10);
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

double FleetDocumentRater::rateBrokerageByRoute(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.BROKERAGEBYROUTE", 1.00);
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

double FleetDocumentRater::rateReserveByClass(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.RESERVEBYCLASS", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDocumentRater::rateLevyByAge(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.LEVYBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double FleetDocumentRater::rateBrokerageForPeril(const FleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("FLEET_DOCUMENT.BROKERAGEFORPERIL", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
