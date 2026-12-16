// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetDeductibleRater::ApacFleetDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet deductible");
    }
}

double ApacFleetDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetDeductibleRater::baseRate(const ApacFleetDeductibleInput& in) const {
    const double rate = lookup("APAC_FLEET_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacFleetDeductibleRater::validate(const ApacFleetDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacFleetDeductibleRater::rateExcessForPeril(const ApacFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEDUCTIBLE.EXCESSFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetDeductibleRater::rateLevyByRoute(const ApacFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEDUCTIBLE.LEVYBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetDeductibleRater::rateSurcharge(const ApacFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEDUCTIBLE.SURCHARGE", 1.10);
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

double ApacFleetDeductibleRater::rateDiscountForTerm(const ApacFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEDUCTIBLE.DISCOUNTFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetDeductibleRater::rateExcessByRoute(const ApacFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEDUCTIBLE.EXCESSBYROUTE", 1.10);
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

double ApacFleetDeductibleRater::rateSurchargeForPeril(const ApacFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEDUCTIBLE.SURCHARGEFORPERIL", 1.10);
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

double ApacFleetDeductibleRater::rateBrokerageByClass(const ApacFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEDUCTIBLE.BROKERAGEBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetDeductibleRater::rateDiscountForPeril(const ApacFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEDUCTIBLE.DISCOUNTFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetDeductibleRater::rateReserve(const ApacFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEDUCTIBLE.RESERVE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetDeductibleRater::rateCommissionByAge(const ApacFleetDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_DEDUCTIBLE.COMMISSIONBYAGE", 0.95);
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

}  // namespace qnm::pricing
