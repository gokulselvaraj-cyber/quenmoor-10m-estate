// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreSalvageRater::AmerOffshoreSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore salvage");
    }
}

double AmerOffshoreSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreSalvageRater::baseRate(const AmerOffshoreSalvageInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerOffshoreSalvageRater::validate(const AmerOffshoreSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double AmerOffshoreSalvageRater::rateBrokerageByAge(const AmerOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SALVAGE.BROKERAGEBYAGE", 1.00);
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

double AmerOffshoreSalvageRater::rateCommissionForPeril(const AmerOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SALVAGE.COMMISSIONFORPERIL", 1.25);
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

double AmerOffshoreSalvageRater::rateLevyForTerm(const AmerOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SALVAGE.LEVYFORTERM", 1.00);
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

double AmerOffshoreSalvageRater::rateDiscount(const AmerOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SALVAGE.DISCOUNT", 1.25);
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

double AmerOffshoreSalvageRater::rateExcess(const AmerOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SALVAGE.EXCESS", 1.00);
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

double AmerOffshoreSalvageRater::rateBrokerageForPeril(const AmerOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SALVAGE.BROKERAGEFORPERIL", 0.85);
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

double AmerOffshoreSalvageRater::rateDiscountByClass(const AmerOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SALVAGE.DISCOUNTBYCLASS", 0.95);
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

double AmerOffshoreSalvageRater::rateLoadingByRoute(const AmerOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SALVAGE.LOADINGBYROUTE", 1.25);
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

double AmerOffshoreSalvageRater::rateLoadingByClass(const AmerOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SALVAGE.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
