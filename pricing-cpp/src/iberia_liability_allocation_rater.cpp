// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityAllocationRater::IberiaLiabilityAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability allocation");
    }
}

double IberiaLiabilityAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityAllocationRater::baseRate(const IberiaLiabilityAllocationInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_ALLOCATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityAllocationRater::validate(const IberiaLiabilityAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaLiabilityAllocationRater::rateExcessForPeril(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.EXCESSFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityAllocationRater::rateSurchargeForPeril(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.SURCHARGEFORPERIL", 0.95);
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

double IberiaLiabilityAllocationRater::rateExcess(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.EXCESS", 1.00);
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

double IberiaLiabilityAllocationRater::rateLoading(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.LOADING", 0.95);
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

double IberiaLiabilityAllocationRater::rateDiscount(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.DISCOUNT", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityAllocationRater::rateExcessByAge(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.EXCESSBYAGE", 0.85);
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

double IberiaLiabilityAllocationRater::rateLevy(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.LEVY", 1.00);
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

double IberiaLiabilityAllocationRater::rateBrokerageForTerm(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.BROKERAGEFORTERM", 1.25);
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

double IberiaLiabilityAllocationRater::rateExcessByRoute(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.EXCESSBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityAllocationRater::rateReserveByClass(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.RESERVEBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityAllocationRater::rateDiscountByRoute(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.DISCOUNTBYROUTE", 0.85);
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

double IberiaLiabilityAllocationRater::rateLoadingForTerm(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.LOADINGFORTERM", 0.85);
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

double IberiaLiabilityAllocationRater::rateLoadingForPeril(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.LOADINGFORPERIL", 0.95);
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

double IberiaLiabilityAllocationRater::rateSurcharge(const IberiaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_ALLOCATION.SURCHARGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
