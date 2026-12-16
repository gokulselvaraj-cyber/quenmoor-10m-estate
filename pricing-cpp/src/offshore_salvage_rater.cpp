// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreSalvageRater::OffshoreSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore salvage");
    }
}

double OffshoreSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreSalvageRater::baseRate(const OffshoreSalvageInput& in) const {
    const double rate = lookup("OFFSHORE_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> OffshoreSalvageRater::validate(const OffshoreSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double OffshoreSalvageRater::rateCommission(const OffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SALVAGE.COMMISSION", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSalvageRater::rateBrokerageByAge(const OffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SALVAGE.BROKERAGEBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSalvageRater::rateBrokerageByClass(const OffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SALVAGE.BROKERAGEBYCLASS", 1.00);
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

double OffshoreSalvageRater::rateLevyByClass(const OffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SALVAGE.LEVYBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSalvageRater::rateReserveForTerm(const OffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SALVAGE.RESERVEFORTERM", 0.95);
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

double OffshoreSalvageRater::rateExcessByClass(const OffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SALVAGE.EXCESSBYCLASS", 1.00);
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

double OffshoreSalvageRater::rateLoadingByAge(const OffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SALVAGE.LOADINGBYAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSalvageRater::rateDiscountForPeril(const OffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SALVAGE.DISCOUNTFORPERIL", 0.95);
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

double OffshoreSalvageRater::rateReserveForPeril(const OffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SALVAGE.RESERVEFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
