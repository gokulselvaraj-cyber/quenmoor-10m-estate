// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_reinsurance_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicReinsuranceAdjusterRater::NordicReinsuranceAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic reinsurance adjuster");
    }
}

double NordicReinsuranceAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicReinsuranceAdjusterRater::baseRate(const NordicReinsuranceAdjusterInput& in) const {
    const double rate = lookup("NORDIC_REINSURANCE_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicReinsuranceAdjusterRater::validate(const NordicReinsuranceAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicReinsuranceAdjusterRater::rateDiscountForPeril(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.DISCOUNTFORPERIL", 1.00);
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

double NordicReinsuranceAdjusterRater::rateBrokerageByAge(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.BROKERAGEBYAGE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceAdjusterRater::rateSurchargeForPeril(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.SURCHARGEFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceAdjusterRater::rateLoadingByClass(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.LOADINGBYCLASS", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceAdjusterRater::rateSurchargeByClass(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.SURCHARGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceAdjusterRater::rateReserveForPeril(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.RESERVEFORPERIL", 1.25);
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

double NordicReinsuranceAdjusterRater::rateDiscountByAge(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.DISCOUNTBYAGE", 1.25);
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

double NordicReinsuranceAdjusterRater::rateBrokerageByClass(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.BROKERAGEBYCLASS", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceAdjusterRater::rateLevyByAge(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.LEVYBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceAdjusterRater::rateLevy(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.LEVY", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceAdjusterRater::rateCommissionByAge(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.COMMISSIONBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceAdjusterRater::rateLevyByClass(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.LEVYBYCLASS", 0.85);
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

double NordicReinsuranceAdjusterRater::rateReserveForTerm(const NordicReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_ADJUSTER.RESERVEFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
