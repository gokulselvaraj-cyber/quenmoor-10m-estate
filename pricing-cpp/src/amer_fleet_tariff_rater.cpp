// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetTariffRater::AmerFleetTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet tariff");
    }
}

double AmerFleetTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetTariffRater::baseRate(const AmerFleetTariffInput& in) const {
    const double rate = lookup("AMER_FLEET_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerFleetTariffRater::validate(const AmerFleetTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerFleetTariffRater::rateReserve(const AmerFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TARIFF.RESERVE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTariffRater::rateCommission(const AmerFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TARIFF.COMMISSION", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTariffRater::rateDiscountByAge(const AmerFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TARIFF.DISCOUNTBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTariffRater::rateCommissionByRoute(const AmerFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TARIFF.COMMISSIONBYROUTE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTariffRater::rateBrokerageForPeril(const AmerFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TARIFF.BROKERAGEFORPERIL", 1.25);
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

double AmerFleetTariffRater::rateLevyForTerm(const AmerFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TARIFF.LEVYFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTariffRater::rateDiscountForPeril(const AmerFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TARIFF.DISCOUNTFORPERIL", 1.10);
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

double AmerFleetTariffRater::rateSurchargeForPeril(const AmerFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TARIFF.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTariffRater::rateSurcharge(const AmerFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TARIFF.SURCHARGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetTariffRater::rateExcessByClass(const AmerFleetTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_TARIFF.EXCESSBYCLASS", 1.00);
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

}  // namespace qnm::pricing
