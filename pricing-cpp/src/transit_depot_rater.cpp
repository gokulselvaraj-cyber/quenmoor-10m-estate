// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitDepotRater::TransitDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit depot");
    }
}

double TransitDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitDepotRater::baseRate(const TransitDepotInput& in) const {
    const double rate = lookup("TRANSIT_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> TransitDepotRater::validate(const TransitDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double TransitDepotRater::rateBrokerageForPeril(const TransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DEPOT.BROKERAGEFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitDepotRater::rateLevy(const TransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DEPOT.LEVY", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitDepotRater::rateSurchargeByAge(const TransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DEPOT.SURCHARGEBYAGE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitDepotRater::rateBrokerageByClass(const TransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DEPOT.BROKERAGEBYCLASS", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitDepotRater::rateReserveForTerm(const TransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DEPOT.RESERVEFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitDepotRater::rateLevyForPeril(const TransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DEPOT.LEVYFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitDepotRater::rateDiscountForPeril(const TransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DEPOT.DISCOUNTFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitDepotRater::rateBrokerageByRoute(const TransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DEPOT.BROKERAGEBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitDepotRater::rateReserveForPeril(const TransitDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_DEPOT.RESERVEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
