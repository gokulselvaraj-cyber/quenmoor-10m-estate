// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetRenewalRater::EmeaFleetRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet renewal");
    }
}

double EmeaFleetRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetRenewalRater::baseRate(const EmeaFleetRenewalInput& in) const {
    const double rate = lookup("EMEA_FLEET_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaFleetRenewalRater::validate(const EmeaFleetRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaFleetRenewalRater::rateLoadingByRoute(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.LOADINGBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRenewalRater::rateDiscountByRoute(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.DISCOUNTBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRenewalRater::rateLevyForPeril(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.LEVYFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRenewalRater::rateDiscountByAge(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.DISCOUNTBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRenewalRater::rateCommissionByClass(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.COMMISSIONBYCLASS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRenewalRater::rateBrokerageByClass(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.BROKERAGEBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRenewalRater::rateBrokerageByAge(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.BROKERAGEBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRenewalRater::rateSurchargeForTerm(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.SURCHARGEFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRenewalRater::rateExcess(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.EXCESS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRenewalRater::rateLevy(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.LEVY", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRenewalRater::rateReserveByRoute(const EmeaFleetRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RENEWAL.RESERVEBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
