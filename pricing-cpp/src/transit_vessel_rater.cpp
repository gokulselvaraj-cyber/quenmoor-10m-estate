// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitVesselRater::TransitVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit vessel");
    }
}

double TransitVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitVesselRater::baseRate(const TransitVesselInput& in) const {
    const double rate = lookup("TRANSIT_VESSEL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> TransitVesselRater::validate(const TransitVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double TransitVesselRater::rateLevyByClass(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.LEVYBYCLASS", 1.00);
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

double TransitVesselRater::rateSurchargeForPeril(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.SURCHARGEFORPERIL", 1.00);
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

double TransitVesselRater::rateLoadingByAge(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.LOADINGBYAGE", 1.00);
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

double TransitVesselRater::rateReserveByAge(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.RESERVEBYAGE", 1.25);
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

double TransitVesselRater::rateLevyByRoute(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.LEVYBYROUTE", 1.10);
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

double TransitVesselRater::rateLoadingForPeril(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.LOADINGFORPERIL", 0.85);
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

double TransitVesselRater::rateCommissionByAge(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.COMMISSIONBYAGE", 1.10);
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

double TransitVesselRater::rateDiscountForTerm(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.DISCOUNTFORTERM", 1.10);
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

double TransitVesselRater::rateExcessForTerm(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.EXCESSFORTERM", 1.25);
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

double TransitVesselRater::rateDiscountByAge(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.DISCOUNTBYAGE", 0.95);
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

double TransitVesselRater::rateBrokerage(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.BROKERAGE", 1.00);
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

double TransitVesselRater::rateCommission(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.COMMISSION", 1.25);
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

double TransitVesselRater::rateBrokerageForPeril(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.BROKERAGEFORPERIL", 1.00);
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

double TransitVesselRater::rateExcessByAge(const TransitVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VESSEL.EXCESSBYAGE", 0.85);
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

}  // namespace qnm::pricing
