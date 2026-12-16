// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceVoyageRater::GulfReinsuranceVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance voyage");
    }
}

double GulfReinsuranceVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceVoyageRater::baseRate(const GulfReinsuranceVoyageInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceVoyageRater::validate(const GulfReinsuranceVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double GulfReinsuranceVoyageRater::rateDiscountByClass(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.DISCOUNTBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceVoyageRater::rateExcessForPeril(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.EXCESSFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceVoyageRater::rateReserveByClass(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.RESERVEBYCLASS", 1.25);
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

double GulfReinsuranceVoyageRater::rateLoadingByRoute(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.LOADINGBYROUTE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceVoyageRater::rateCommissionForTerm(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.COMMISSIONFORTERM", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceVoyageRater::rateReserveForPeril(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.RESERVEFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceVoyageRater::rateLoading(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.LOADING", 1.10);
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

double GulfReinsuranceVoyageRater::rateDiscountForTerm(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.DISCOUNTFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceVoyageRater::rateDiscountByAge(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.DISCOUNTBYAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceVoyageRater::rateLevyByAge(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.LEVYBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceVoyageRater::rateDiscountByRoute(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.DISCOUNTBYROUTE", 1.00);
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

double GulfReinsuranceVoyageRater::rateSurcharge(const GulfReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_VOYAGE.SURCHARGE", 1.10);
    if (in.gross_amount > 25000000) {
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
