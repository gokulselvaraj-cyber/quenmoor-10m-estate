// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitContainerRater::TransitContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit container");
    }
}

double TransitContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitContainerRater::baseRate(const TransitContainerInput& in) const {
    const double rate = lookup("TRANSIT_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> TransitContainerRater::validate(const TransitContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double TransitContainerRater::rateLoadingByAge(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.LOADINGBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitContainerRater::rateCommissionByRoute(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.COMMISSIONBYROUTE", 0.85);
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

double TransitContainerRater::rateExcessByRoute(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.EXCESSBYROUTE", 1.25);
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

double TransitContainerRater::rateBrokerageByRoute(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.BROKERAGEBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitContainerRater::rateCommissionByClass(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.COMMISSIONBYCLASS", 1.10);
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

double TransitContainerRater::rateDiscountByClass(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.DISCOUNTBYCLASS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitContainerRater::rateLevyForPeril(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.LEVYFORPERIL", 1.25);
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

double TransitContainerRater::rateDiscountForTerm(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.DISCOUNTFORTERM", 1.25);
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

double TransitContainerRater::rateCommissionForPeril(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.COMMISSIONFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitContainerRater::rateSurchargeByRoute(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.SURCHARGEBYROUTE", 0.95);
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

double TransitContainerRater::rateLoadingForPeril(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.LOADINGFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitContainerRater::rateLoading(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.LOADING", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitContainerRater::rateDiscountForPeril(const TransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CONTAINER.DISCOUNTFORPERIL", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
