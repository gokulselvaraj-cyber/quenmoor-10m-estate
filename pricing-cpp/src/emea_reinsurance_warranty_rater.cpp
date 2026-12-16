// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceWarrantyRater::EmeaReinsuranceWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance warranty");
    }
}

double EmeaReinsuranceWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceWarrantyRater::baseRate(const EmeaReinsuranceWarrantyInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceWarrantyRater::validate(const EmeaReinsuranceWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaReinsuranceWarrantyRater::rateSurcharge(const EmeaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_WARRANTY.SURCHARGE", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceWarrantyRater::rateLevyByClass(const EmeaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_WARRANTY.LEVYBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceWarrantyRater::rateBrokerageForTerm(const EmeaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_WARRANTY.BROKERAGEFORTERM", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceWarrantyRater::rateReserveByAge(const EmeaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_WARRANTY.RESERVEBYAGE", 1.00);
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

double EmeaReinsuranceWarrantyRater::rateBrokerageForPeril(const EmeaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_WARRANTY.BROKERAGEFORPERIL", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceWarrantyRater::rateReserveForTerm(const EmeaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_WARRANTY.RESERVEFORTERM", 1.25);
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

double EmeaReinsuranceWarrantyRater::rateBrokerageByClass(const EmeaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_WARRANTY.BROKERAGEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
