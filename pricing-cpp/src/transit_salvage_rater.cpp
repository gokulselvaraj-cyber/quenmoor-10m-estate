// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitSalvageRater::TransitSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit salvage");
    }
}

double TransitSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitSalvageRater::baseRate(const TransitSalvageInput& in) const {
    const double rate = lookup("TRANSIT_SALVAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> TransitSalvageRater::validate(const TransitSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double TransitSalvageRater::rateSurchargeForPeril(const TransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SALVAGE.SURCHARGEFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSalvageRater::rateCommissionForPeril(const TransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SALVAGE.COMMISSIONFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSalvageRater::rateDiscountByClass(const TransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SALVAGE.DISCOUNTBYCLASS", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSalvageRater::rateExcessForTerm(const TransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SALVAGE.EXCESSFORTERM", 0.85);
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

double TransitSalvageRater::rateLoadingForTerm(const TransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SALVAGE.LOADINGFORTERM", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSalvageRater::rateLevyForPeril(const TransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SALVAGE.LEVYFORPERIL", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSalvageRater::rateBrokerageByClass(const TransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SALVAGE.BROKERAGEBYCLASS", 0.85);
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

double TransitSalvageRater::rateSurchargeByRoute(const TransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SALVAGE.SURCHARGEBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSalvageRater::rateReserve(const TransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SALVAGE.RESERVE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
