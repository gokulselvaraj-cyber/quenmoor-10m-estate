// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitPremiumRater::ApacTransitPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit premium");
    }
}

double ApacTransitPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitPremiumRater::baseRate(const ApacTransitPremiumInput& in) const {
    const double rate = lookup("APAC_TRANSIT_PREMIUM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacTransitPremiumRater::validate(const ApacTransitPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacTransitPremiumRater::rateExcessForPeril(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.EXCESSFORPERIL", 0.85);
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

double ApacTransitPremiumRater::rateExcessForTerm(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.EXCESSFORTERM", 1.25);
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

double ApacTransitPremiumRater::rateDiscountByAge(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.DISCOUNTBYAGE", 0.95);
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

double ApacTransitPremiumRater::rateBrokerageForTerm(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.BROKERAGEFORTERM", 0.85);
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

double ApacTransitPremiumRater::rateReserveForTerm(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.RESERVEFORTERM", 0.95);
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

double ApacTransitPremiumRater::rateReserveForPeril(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.RESERVEFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitPremiumRater::rateExcess(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.EXCESS", 1.00);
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

double ApacTransitPremiumRater::rateCommissionByRoute(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.COMMISSIONBYROUTE", 0.95);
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

double ApacTransitPremiumRater::rateCommissionForTerm(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.COMMISSIONFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitPremiumRater::rateCommissionForPeril(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.COMMISSIONFORPERIL", 1.00);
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

double ApacTransitPremiumRater::rateExcessByAge(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.EXCESSBYAGE", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitPremiumRater::rateSurchargeByClass(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.SURCHARGEBYCLASS", 1.00);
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

double ApacTransitPremiumRater::rateDiscountByClass(const ApacTransitPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_PREMIUM.DISCOUNTBYCLASS", 0.85);
    if (in.container_count > 50000) {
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
