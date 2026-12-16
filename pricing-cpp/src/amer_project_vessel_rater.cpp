// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectVesselRater::AmerProjectVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project vessel");
    }
}

double AmerProjectVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectVesselRater::baseRate(const AmerProjectVesselInput& in) const {
    const double rate = lookup("AMER_PROJECT_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerProjectVesselRater::validate(const AmerProjectVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerProjectVesselRater::rateExcessByRoute(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.EXCESSBYROUTE", 0.85);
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

double AmerProjectVesselRater::rateReserveByRoute(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.RESERVEBYROUTE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVesselRater::rateLoadingForPeril(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVesselRater::rateReserve(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.RESERVE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVesselRater::rateLevy(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.LEVY", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVesselRater::rateSurchargeByAge(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVesselRater::rateBrokerageByRoute(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.BROKERAGEBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVesselRater::rateLevyByRoute(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.LEVYBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVesselRater::rateDiscountByAge(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.DISCOUNTBYAGE", 1.00);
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

double AmerProjectVesselRater::rateSurchargeForPeril(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.SURCHARGEFORPERIL", 1.25);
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

double AmerProjectVesselRater::rateCommission(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.COMMISSION", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVesselRater::rateReserveByClass(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.RESERVEBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVesselRater::rateDiscountByRoute(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.DISCOUNTBYROUTE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectVesselRater::rateSurchargeByClass(const AmerProjectVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_VESSEL.SURCHARGEBYCLASS", 1.10);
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
