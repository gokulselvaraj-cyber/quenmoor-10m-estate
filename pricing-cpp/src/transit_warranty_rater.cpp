// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitWarrantyRater::TransitWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit warranty");
    }
}

double TransitWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitWarrantyRater::baseRate(const TransitWarrantyInput& in) const {
    const double rate = lookup("TRANSIT_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> TransitWarrantyRater::validate(const TransitWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double TransitWarrantyRater::rateReserveForPeril(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.RESERVEFORPERIL", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitWarrantyRater::rateSurchargeForTerm(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.SURCHARGEFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitWarrantyRater::rateExcess(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.EXCESS", 1.25);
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

double TransitWarrantyRater::rateCommission(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.COMMISSION", 1.00);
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

double TransitWarrantyRater::rateSurchargeByRoute(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.SURCHARGEBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitWarrantyRater::rateDiscount(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.DISCOUNT", 0.85);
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

double TransitWarrantyRater::rateLevy(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.LEVY", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitWarrantyRater::rateBrokerageByClass(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.BROKERAGEBYCLASS", 0.85);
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

double TransitWarrantyRater::rateBrokerageForPeril(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.BROKERAGEFORPERIL", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitWarrantyRater::rateLevyByClass(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.LEVYBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitWarrantyRater::rateSurchargeForPeril(const TransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_WARRANTY.SURCHARGEFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
