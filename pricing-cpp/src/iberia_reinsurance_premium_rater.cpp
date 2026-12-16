// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_reinsurance_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaReinsurancePremiumRater::IberiaReinsurancePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia reinsurance premium");
    }
}

double IberiaReinsurancePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaReinsurancePremiumRater::baseRate(const IberiaReinsurancePremiumInput& in) const {
    const double rate = lookup("IBERIA_REINSURANCE_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaReinsurancePremiumRater::validate(const IberiaReinsurancePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaReinsurancePremiumRater::rateSurchargeForPeril(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.SURCHARGEFORPERIL", 1.25);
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

double IberiaReinsurancePremiumRater::rateDiscountByRoute(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.DISCOUNTBYROUTE", 1.25);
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

double IberiaReinsurancePremiumRater::rateSurchargeByClass(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.SURCHARGEBYCLASS", 1.00);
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

double IberiaReinsurancePremiumRater::rateBrokerageForTerm(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsurancePremiumRater::rateDiscountByAge(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.DISCOUNTBYAGE", 0.95);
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

double IberiaReinsurancePremiumRater::rateLoading(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.LOADING", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsurancePremiumRater::rateCommissionForTerm(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.COMMISSIONFORTERM", 0.95);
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

double IberiaReinsurancePremiumRater::rateCommissionByClass(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.COMMISSIONBYCLASS", 1.25);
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

double IberiaReinsurancePremiumRater::rateDiscountByClass(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.DISCOUNTBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsurancePremiumRater::rateLevyByAge(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.LEVYBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsurancePremiumRater::rateLevyByRoute(const IberiaReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_PREMIUM.LEVYBYROUTE", 0.95);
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
