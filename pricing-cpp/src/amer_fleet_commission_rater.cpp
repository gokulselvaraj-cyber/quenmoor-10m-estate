// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetCommissionRater::AmerFleetCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet commission");
    }
}

double AmerFleetCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetCommissionRater::baseRate(const AmerFleetCommissionInput& in) const {
    const double rate = lookup("AMER_FLEET_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> AmerFleetCommissionRater::validate(const AmerFleetCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerFleetCommissionRater::rateReserveByAge(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.RESERVEBYAGE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateBrokerageForTerm(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.BROKERAGEFORTERM", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateBrokerageByRoute(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.BROKERAGEBYROUTE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateDiscountByRoute(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.DISCOUNTBYROUTE", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateSurchargeByClass(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.SURCHARGEBYCLASS", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateExcessForPeril(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.EXCESSFORPERIL", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateExcessByClass(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.EXCESSBYCLASS", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateCommission(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.COMMISSION", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateLoading(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.LOADING", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateDiscountForTerm(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.DISCOUNTFORTERM", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateReserveForTerm(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.RESERVEFORTERM", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetCommissionRater::rateLoadingByAge(const AmerFleetCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_COMMISSION.LOADINGBYAGE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
