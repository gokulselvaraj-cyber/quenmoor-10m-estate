// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitInstalmentRater::TransitInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit instalment");
    }
}

double TransitInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitInstalmentRater::baseRate(const TransitInstalmentInput& in) const {
    const double rate = lookup("TRANSIT_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> TransitInstalmentRater::validate(const TransitInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double TransitInstalmentRater::rateSurchargeForPeril(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInstalmentRater::rateCommissionByRoute(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.COMMISSIONBYROUTE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInstalmentRater::rateDiscountForPeril(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.DISCOUNTFORPERIL", 0.85);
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

double TransitInstalmentRater::rateLoadingForTerm(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.LOADINGFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInstalmentRater::rateCommissionByClass(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.COMMISSIONBYCLASS", 1.00);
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

double TransitInstalmentRater::rateExcessForTerm(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.EXCESSFORTERM", 0.85);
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

double TransitInstalmentRater::rateBrokerage(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.BROKERAGE", 0.95);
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

double TransitInstalmentRater::rateLoadingByClass(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.LOADINGBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitInstalmentRater::rateBrokerageByClass(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.BROKERAGEBYCLASS", 1.10);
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

double TransitInstalmentRater::rateLevyForTerm(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.LEVYFORTERM", 1.10);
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

double TransitInstalmentRater::rateBrokerageByRoute(const TransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_INSTALMENT.BROKERAGEBYROUTE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
