// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_storage_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfStorageBordereauRater::GulfStorageBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf storage bordereau");
    }
}

double GulfStorageBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfStorageBordereauRater::baseRate(const GulfStorageBordereauInput& in) const {
    const double rate = lookup("GULF_STORAGE_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfStorageBordereauRater::validate(const GulfStorageBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfStorageBordereauRater::rateExcess(const GulfStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_BORDEREAU.EXCESS", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageBordereauRater::rateCommissionByAge(const GulfStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_BORDEREAU.COMMISSIONBYAGE", 1.25);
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

double GulfStorageBordereauRater::rateDiscountByClass(const GulfStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_BORDEREAU.DISCOUNTBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageBordereauRater::rateSurchargeForPeril(const GulfStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_BORDEREAU.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageBordereauRater::rateReserve(const GulfStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_BORDEREAU.RESERVE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfStorageBordereauRater::rateExcessByAge(const GulfStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_STORAGE_BORDEREAU.EXCESSBYAGE", 1.00);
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

}  // namespace qnm::pricing
