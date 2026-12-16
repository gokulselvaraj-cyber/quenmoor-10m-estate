// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineWarrantyRater::GulfMarineWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine warranty");
    }
}

double GulfMarineWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineWarrantyRater::baseRate(const GulfMarineWarrantyInput& in) const {
    const double rate = lookup("GULF_MARINE_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfMarineWarrantyRater::validate(const GulfMarineWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double GulfMarineWarrantyRater::rateLevy(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.LEVY", 1.25);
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

double GulfMarineWarrantyRater::rateDiscountByRoute(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.DISCOUNTBYROUTE", 0.85);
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

double GulfMarineWarrantyRater::rateBrokerageByAge(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.BROKERAGEBYAGE", 1.10);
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

double GulfMarineWarrantyRater::rateCommissionByAge(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.COMMISSIONBYAGE", 1.10);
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

double GulfMarineWarrantyRater::rateLoadingByAge(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.LOADINGBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineWarrantyRater::rateExcessByRoute(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.EXCESSBYROUTE", 1.10);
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

double GulfMarineWarrantyRater::rateLoadingForPeril(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.LOADINGFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineWarrantyRater::rateReserveForPeril(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.RESERVEFORPERIL", 0.85);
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

double GulfMarineWarrantyRater::rateCommissionForPeril(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.COMMISSIONFORPERIL", 1.25);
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

double GulfMarineWarrantyRater::rateExcessByAge(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.EXCESSBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineWarrantyRater::rateCommission(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.COMMISSION", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineWarrantyRater::rateLevyForTerm(const GulfMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_WARRANTY.LEVYFORTERM", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
