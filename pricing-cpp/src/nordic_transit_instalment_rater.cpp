// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitInstalmentRater::NordicTransitInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit instalment");
    }
}

double NordicTransitInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitInstalmentRater::baseRate(const NordicTransitInstalmentInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicTransitInstalmentRater::validate(const NordicTransitInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicTransitInstalmentRater::rateLevy(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.LEVY", 0.95);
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

double NordicTransitInstalmentRater::rateCommissionForPeril(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.COMMISSIONFORPERIL", 0.95);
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

double NordicTransitInstalmentRater::rateBrokerageForPeril(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.BROKERAGEFORPERIL", 0.85);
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

double NordicTransitInstalmentRater::rateReserveForPeril(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.RESERVEFORPERIL", 1.00);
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

double NordicTransitInstalmentRater::rateBrokerage(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.BROKERAGE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInstalmentRater::rateSurchargeForTerm(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.SURCHARGEFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInstalmentRater::rateReserveByClass(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.RESERVEBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInstalmentRater::rateExcessByRoute(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.EXCESSBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInstalmentRater::rateLevyForPeril(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.LEVYFORPERIL", 1.25);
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

double NordicTransitInstalmentRater::rateSurchargeByClass(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.SURCHARGEBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInstalmentRater::rateDiscountByClass(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.DISCOUNTBYCLASS", 0.95);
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

double NordicTransitInstalmentRater::rateLoadingByRoute(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.LOADINGBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitInstalmentRater::rateExcessForTerm(const NordicTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_INSTALMENT.EXCESSFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
