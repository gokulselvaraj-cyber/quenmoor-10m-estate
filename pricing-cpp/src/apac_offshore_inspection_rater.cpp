// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreInspectionRater::ApacOffshoreInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore inspection");
    }
}

double ApacOffshoreInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreInspectionRater::baseRate(const ApacOffshoreInspectionInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacOffshoreInspectionRater::validate(const ApacOffshoreInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacOffshoreInspectionRater::rateBrokerage(const ApacOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSPECTION.BROKERAGE", 1.25);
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

double ApacOffshoreInspectionRater::rateLevyByAge(const ApacOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSPECTION.LEVYBYAGE", 1.00);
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

double ApacOffshoreInspectionRater::rateExcessByClass(const ApacOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSPECTION.EXCESSBYCLASS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreInspectionRater::rateLoadingByClass(const ApacOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSPECTION.LOADINGBYCLASS", 0.85);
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

double ApacOffshoreInspectionRater::rateExcessForPeril(const ApacOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSPECTION.EXCESSFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreInspectionRater::rateLevyByRoute(const ApacOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSPECTION.LEVYBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
