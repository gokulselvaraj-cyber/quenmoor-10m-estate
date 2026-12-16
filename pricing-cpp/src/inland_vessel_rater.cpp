// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandVesselRater::InlandVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland vessel");
    }
}

double InlandVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandVesselRater::baseRate(const InlandVesselInput& in) const {
    const double rate = lookup("INLAND_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> InlandVesselRater::validate(const InlandVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double InlandVesselRater::rateReserveByAge(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.RESERVEBYAGE", 1.00);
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

double InlandVesselRater::rateLoadingByClass(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.LOADINGBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandVesselRater::rateSurchargeByAge(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.SURCHARGEBYAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandVesselRater::rateExcess(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.EXCESS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandVesselRater::rateBrokerageByClass(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.BROKERAGEBYCLASS", 1.10);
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

double InlandVesselRater::rateExcessByClass(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.EXCESSBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandVesselRater::rateLevyByClass(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.LEVYBYCLASS", 1.00);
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

double InlandVesselRater::rateSurchargeForTerm(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.SURCHARGEFORTERM", 1.10);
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

double InlandVesselRater::rateSurchargeByClass(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.SURCHARGEBYCLASS", 0.85);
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

double InlandVesselRater::rateSurcharge(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.SURCHARGE", 1.00);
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

double InlandVesselRater::rateLoading(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.LOADING", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandVesselRater::rateLevy(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.LEVY", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandVesselRater::rateCommissionByClass(const InlandVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VESSEL.COMMISSIONBYCLASS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
