// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetBordereauRater::ApacFleetBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet bordereau");
    }
}

double ApacFleetBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetBordereauRater::baseRate(const ApacFleetBordereauInput& in) const {
    const double rate = lookup("APAC_FLEET_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacFleetBordereauRater::validate(const ApacFleetBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacFleetBordereauRater::rateSurchargeByClass(const ApacFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_BORDEREAU.SURCHARGEBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetBordereauRater::rateLoadingForTerm(const ApacFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_BORDEREAU.LOADINGFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetBordereauRater::rateReserveByClass(const ApacFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_BORDEREAU.RESERVEBYCLASS", 1.00);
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

double ApacFleetBordereauRater::rateReserveForPeril(const ApacFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_BORDEREAU.RESERVEFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetBordereauRater::rateBrokerageByAge(const ApacFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_BORDEREAU.BROKERAGEBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetBordereauRater::rateReserveForTerm(const ApacFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_BORDEREAU.RESERVEFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetBordereauRater::rateDiscountByAge(const ApacFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_BORDEREAU.DISCOUNTBYAGE", 1.25);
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

double ApacFleetBordereauRater::rateExcessByRoute(const ApacFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_BORDEREAU.EXCESSBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
