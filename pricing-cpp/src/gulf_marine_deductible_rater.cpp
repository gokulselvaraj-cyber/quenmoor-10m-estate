// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineDeductibleRater::GulfMarineDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine deductible");
    }
}

double GulfMarineDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineDeductibleRater::baseRate(const GulfMarineDeductibleInput& in) const {
    const double rate = lookup("GULF_MARINE_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfMarineDeductibleRater::validate(const GulfMarineDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double GulfMarineDeductibleRater::rateLoadingForPeril(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.LOADINGFORPERIL", 1.25);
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

double GulfMarineDeductibleRater::rateReserveForPeril(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.RESERVEFORPERIL", 1.25);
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

double GulfMarineDeductibleRater::rateCommissionByClass(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.COMMISSIONBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineDeductibleRater::rateReserve(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.RESERVE", 0.95);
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

double GulfMarineDeductibleRater::rateReserveForTerm(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.RESERVEFORTERM", 1.25);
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

double GulfMarineDeductibleRater::rateDiscount(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.DISCOUNT", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineDeductibleRater::rateLoadingByAge(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.LOADINGBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineDeductibleRater::rateCommission(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.COMMISSION", 0.95);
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

double GulfMarineDeductibleRater::rateLevy(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.LEVY", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineDeductibleRater::rateExcess(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.EXCESS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineDeductibleRater::rateLevyByRoute(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.LEVYBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineDeductibleRater::rateCommissionForTerm(const GulfMarineDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_DEDUCTIBLE.COMMISSIONFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
