// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitVesselRater::ApacTransitVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit vessel");
    }
}

double ApacTransitVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitVesselRater::baseRate(const ApacTransitVesselInput& in) const {
    const double rate = lookup("APAC_TRANSIT_VESSEL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacTransitVesselRater::validate(const ApacTransitVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacTransitVesselRater::rateExcessForPeril(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.EXCESSFORPERIL", 0.95);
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

double ApacTransitVesselRater::rateCommissionForPeril(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.COMMISSIONFORPERIL", 1.00);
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

double ApacTransitVesselRater::rateBrokerageForTerm(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.BROKERAGEFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitVesselRater::rateBrokerageByRoute(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.BROKERAGEBYROUTE", 1.25);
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

double ApacTransitVesselRater::rateSurchargeByClass(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.SURCHARGEBYCLASS", 1.25);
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

double ApacTransitVesselRater::rateDiscount(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.DISCOUNT", 0.85);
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

double ApacTransitVesselRater::rateLevyByClass(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.LEVYBYCLASS", 1.25);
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

double ApacTransitVesselRater::rateLoading(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.LOADING", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitVesselRater::rateCommissionByAge(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.COMMISSIONBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitVesselRater::rateReserveForTerm(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.RESERVEFORTERM", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitVesselRater::rateReserveForPeril(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.RESERVEFORPERIL", 0.85);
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

double ApacTransitVesselRater::rateBrokerage(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.BROKERAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitVesselRater::rateDiscountForTerm(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.DISCOUNTFORTERM", 0.85);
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

double ApacTransitVesselRater::rateExcessByRoute(const ApacTransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_VESSEL.EXCESSBYROUTE", 1.10);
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

}  // namespace qnm::pricing
