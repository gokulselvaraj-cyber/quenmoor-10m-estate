// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineVesselRater::EmeaMarineVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine vessel");
    }
}

double EmeaMarineVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineVesselRater::baseRate(const EmeaMarineVesselInput& in) const {
    const double rate = lookup("EMEA_MARINE_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaMarineVesselRater::validate(const EmeaMarineVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaMarineVesselRater::rateExcessForTerm(const EmeaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_VESSEL.EXCESSFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineVesselRater::rateLoading(const EmeaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_VESSEL.LOADING", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineVesselRater::rateSurchargeByRoute(const EmeaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_VESSEL.SURCHARGEBYROUTE", 1.25);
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

double EmeaMarineVesselRater::rateCommissionForPeril(const EmeaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_VESSEL.COMMISSIONFORPERIL", 0.95);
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

double EmeaMarineVesselRater::rateBrokerageByRoute(const EmeaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_VESSEL.BROKERAGEBYROUTE", 1.00);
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

double EmeaMarineVesselRater::rateCommissionByRoute(const EmeaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_VESSEL.COMMISSIONBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineVesselRater::rateBrokerageForPeril(const EmeaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_VESSEL.BROKERAGEFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineVesselRater::rateSurchargeForTerm(const EmeaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_VESSEL.SURCHARGEFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineVesselRater::rateLoadingForPeril(const EmeaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_VESSEL.LOADINGFORPERIL", 0.85);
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

double EmeaMarineVesselRater::rateReserveForTerm(const EmeaMarineVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_VESSEL.RESERVEFORTERM", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
