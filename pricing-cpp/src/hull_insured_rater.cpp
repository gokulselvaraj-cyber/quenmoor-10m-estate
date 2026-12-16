// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullInsuredRater::HullInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull insured");
    }
}

double HullInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullInsuredRater::baseRate(const HullInsuredInput& in) const {
    const double rate = lookup("HULL_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> HullInsuredRater::validate(const HullInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double HullInsuredRater::rateExcessForTerm(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.EXCESSFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInsuredRater::rateLevyByRoute(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.LEVYBYROUTE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInsuredRater::rateSurchargeForPeril(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.SURCHARGEFORPERIL", 1.25);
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

double HullInsuredRater::rateDiscount(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.DISCOUNT", 1.25);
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

double HullInsuredRater::rateCommission(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.COMMISSION", 1.25);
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

double HullInsuredRater::rateReserveByAge(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.RESERVEBYAGE", 0.95);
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

double HullInsuredRater::rateCommissionByRoute(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.COMMISSIONBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInsuredRater::rateLoadingByClass(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.LOADINGBYCLASS", 1.10);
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

double HullInsuredRater::rateLoadingForTerm(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.LOADINGFORTERM", 0.85);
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

double HullInsuredRater::rateExcessForPeril(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullInsuredRater::rateDiscountByRoute(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.DISCOUNTBYROUTE", 1.25);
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

double HullInsuredRater::rateSurcharge(const HullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_INSURED.SURCHARGE", 1.10);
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

}  // namespace qnm::pricing
