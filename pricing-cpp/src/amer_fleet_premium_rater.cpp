// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetPremiumRater::AmerFleetPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet premium");
    }
}

double AmerFleetPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetPremiumRater::baseRate(const AmerFleetPremiumInput& in) const {
    const double rate = lookup("AMER_FLEET_PREMIUM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerFleetPremiumRater::validate(const AmerFleetPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerFleetPremiumRater::rateExcessForPeril(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.EXCESSFORPERIL", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPremiumRater::rateSurchargeByRoute(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.SURCHARGEBYROUTE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPremiumRater::rateReserveForPeril(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.RESERVEFORPERIL", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPremiumRater::rateExcessByRoute(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.EXCESSBYROUTE", 0.95);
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

double AmerFleetPremiumRater::rateExcessByAge(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.EXCESSBYAGE", 1.10);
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

double AmerFleetPremiumRater::rateExcessByClass(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.EXCESSBYCLASS", 0.95);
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

double AmerFleetPremiumRater::rateLoadingForTerm(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.LOADINGFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPremiumRater::rateLoadingByRoute(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.LOADINGBYROUTE", 1.25);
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

double AmerFleetPremiumRater::rateLoadingByClass(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.LOADINGBYCLASS", 0.85);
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

double AmerFleetPremiumRater::rateBrokerageForTerm(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.BROKERAGEFORTERM", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetPremiumRater::rateBrokerageForPeril(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.BROKERAGEFORPERIL", 1.10);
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

double AmerFleetPremiumRater::rateExcess(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.EXCESS", 1.25);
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

double AmerFleetPremiumRater::rateCommissionByRoute(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.COMMISSIONBYROUTE", 0.95);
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

double AmerFleetPremiumRater::rateBrokerage(const AmerFleetPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_PREMIUM.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
