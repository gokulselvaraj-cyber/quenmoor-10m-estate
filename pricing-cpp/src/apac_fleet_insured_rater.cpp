// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetInsuredRater::ApacFleetInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet insured");
    }
}

double ApacFleetInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetInsuredRater::baseRate(const ApacFleetInsuredInput& in) const {
    const double rate = lookup("APAC_FLEET_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacFleetInsuredRater::validate(const ApacFleetInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacFleetInsuredRater::rateBrokerageByAge(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.BROKERAGEBYAGE", 1.10);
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

double ApacFleetInsuredRater::rateReserveByRoute(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.RESERVEBYROUTE", 0.85);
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

double ApacFleetInsuredRater::rateBrokerageByClass(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.BROKERAGEBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInsuredRater::rateExcessForPeril(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.EXCESSFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInsuredRater::rateLoadingForPeril(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.LOADINGFORPERIL", 0.85);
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

double ApacFleetInsuredRater::rateExcess(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.EXCESS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInsuredRater::rateReserveForTerm(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.RESERVEFORTERM", 0.95);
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

double ApacFleetInsuredRater::rateDiscountByClass(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.DISCOUNTBYCLASS", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInsuredRater::rateBrokerageByRoute(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.BROKERAGEBYROUTE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInsuredRater::rateSurchargeByClass(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.SURCHARGEBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInsuredRater::rateSurchargeForTerm(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.SURCHARGEFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInsuredRater::rateDiscountForTerm(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.DISCOUNTFORTERM", 1.00);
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

double ApacFleetInsuredRater::rateLoadingByRoute(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.LOADINGBYROUTE", 0.85);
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

double ApacFleetInsuredRater::rateExcessByRoute(const ApacFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSURED.EXCESSBYROUTE", 1.10);
    if (in.gross_amount > 1000) {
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
