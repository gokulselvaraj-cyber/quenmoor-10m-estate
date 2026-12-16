// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetRetrocessionRater::ApacFleetRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet retrocession");
    }
}

double ApacFleetRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetRetrocessionRater::baseRate(const ApacFleetRetrocessionInput& in) const {
    const double rate = lookup("APAC_FLEET_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacFleetRetrocessionRater::validate(const ApacFleetRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacFleetRetrocessionRater::rateBrokerageForPeril(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.BROKERAGEFORPERIL", 0.85);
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

double ApacFleetRetrocessionRater::rateExcessForTerm(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.EXCESSFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRetrocessionRater::rateBrokerageByAge(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.BROKERAGEBYAGE", 0.85);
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

double ApacFleetRetrocessionRater::rateCommissionForPeril(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.COMMISSIONFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRetrocessionRater::rateLevyForTerm(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.LEVYFORTERM", 0.85);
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

double ApacFleetRetrocessionRater::rateCommission(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.COMMISSION", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRetrocessionRater::rateLevyByAge(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.LEVYBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRetrocessionRater::rateDiscountForPeril(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.DISCOUNTFORPERIL", 1.00);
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

double ApacFleetRetrocessionRater::rateReserveByAge(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.RESERVEBYAGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRetrocessionRater::rateCommissionForTerm(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.COMMISSIONFORTERM", 0.95);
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

double ApacFleetRetrocessionRater::rateExcess(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.EXCESS", 1.10);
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

double ApacFleetRetrocessionRater::rateDiscountForTerm(const ApacFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RETROCESSION.DISCOUNTFORTERM", 1.00);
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
